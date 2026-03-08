#include"SP3Store.h"

SP3Reader::SP3Reader()//constructorr
{
	line = " ";
}

SP3Reader::~SP3Reader()//destructor
{

}

void SP3Reader::LoadSP3File(const string& filename)
noexcept(false) {

	fstream strm(filename, ios::in);
	if (!strm.is_open())
	{
		cout << "File" << filename << "couldn't be opened";

	}
	LoadSP3Data(strm);
	//LoadSP3Header(strm);
}

void SP3Reader::LoadSP3Data(fstream& strm)
{
	for (int i = 0; i < 10000; i++)
	{
		getline(strm, line);

		/*	if (line != "EOF")
			{
				cout << line<<endl;
			}
			else
			{
				break;
			}*/   //to test if sp3file be read correctly

		if (line == "EOF")
			break;


		else if (line[0] == '*')//*  2025  1  1 23 55  0.00000000
		{
			int year = stoi(line.substr(3, 4));
			int month = stoi(line.substr(8, 2));
			int dom = stoi(line.substr(11, 2));
			int hour = stoi(line.substr(14, 2));
			int minute = stoi(line.substr(17, 2));
			double second = stoi(line.substr(20, 10));

			CivilTime t = CivilTime(year, month, dom, hour, minute, second);

			currentEpoch = CivilTime2CommonTime(t);//get Commontime

		}
		else if (line[0] == 'P')//PC42 -24138.226784  12620.101846   6184.013006   -554.976010                    

		{
			string satStr = line.substr(1, 3);
			sat = SatID(satStr);
			Eigen::Matrix<double, 1, 3> pos;
			pos[0] = stod(line.substr(4, 14)) * 1000.0;
			pos[1] = stod(line.substr(18, 14)) * 1000.0;
			pos[2] = stod(line.substr(32, 14)) * 1000.0;//km to m
			SatPositionData[sat][currentEpoch] = pos;
			SatPositionData1[currentEpoch][sat] = pos;//print to test
			double clk;
			clk = stod(line.substr(46, 14)) * 1.0e-6;//microsec to sec
			SatClockData[sat][currentEpoch] = clk;
		}

	}


}
//Lagrange interpolation(8)
PosVel SP3Reader::getPosVel(const SatID& sat, CommonTime& time) {

	Eigen::Matrix<double, 1, 3>Pos, Vel;


	//      λ     ݼ    SatPositionData  У  ҵ   ʶΪ sat    ǿ    ǣ 
	//   ȡ        ʱ ̵ λ     ݣ һ   map<CommonTime, Eigen::Matrix<double,1,3>>    
	//         map   ֵ       EpochPosData  
	// ֮     ǾͿ   ͨ   EpochPosData     ѯ        ڲ ͬʱ ̵ λ á 
	map<CommonTime, Eigen::Matrix<double, 1, 3>>EpochPosData = SatPositionData.at(sat);//	map < SatID, map<CommonTime, Eigen::Matrix<double,1,3>>> SatPositionData;


	map < CommonTime, Eigen::Matrix<double, 1, 3>>::iterator low, it1;
	//it1             Ϊ    map   һ      
	//   it_low = timeMap.lower_bound(2.5); //   һ  >=2.5  
	//   it_up = timeMap.upper_bound(4.5);  //   һ  >2.5  
	low = EpochPosData.lower_bound(time);
	it1 = low;

	bool beginning = false;
	bool ending = false;

	//if time at beginning:
	for (int i = 0; i < 4; i++)
	{
		if (it1 == EpochPosData.begin())
		{
			beginning = true;
			break;
		}
		it1--;
	}

	it1 = low;

	//if time at ending
	for (int i = 0; i < 5; i++)
	{
		if (it1 == EpochPosData.end())
		{
			ending = true;
			break;
		}
		it1++;
	}

	if (beginning)
	{
		it1 = EpochPosData.begin();
	}
	else if (ending) {
		it1 = EpochPosData.end();
		for (int i = 0; i < 10; i++) {
			it1--;
		}
	}
	else {
		for (int i = 0; i < 4; i++)
		{
			it1--;
		}
	}

	CommonTime firstEpoch = it1->first;

	std::vector<double>times, X, Y, Z;

	for (int i = 0; i < 9; i++)
	{
		times.push_back(it1->first - firstEpoch);//reloat
		X.push_back(it1->second[0]);
		Y.push_back(it1->second[1]);
		Z.push_back(it1->second[2]);
		it1++;
	}


	double dt = time - firstEpoch;





	LagrangeInterpolation(times, X, dt, Pos[0], Vel[0]);
	LagrangeInterpolation(times, Y, dt, Pos[1], Vel[1]);
	LagrangeInterpolation(times, Z, dt, Pos[2], Vel[2]);
	//get Pos,Vel of time

	if (EpochPosData.find(time) != EpochPosData.end()) {
		Pos = EpochPosData[time];
	}// ҵõ time  Ӧ ľ ֱ Ӹ ֵ
	PosVel posvel;
	posvel.pos = Pos;
	posvel.vel = Vel;
	return posvel;
}
