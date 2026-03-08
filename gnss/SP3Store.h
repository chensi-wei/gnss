#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include <Eigen/Dense>
#include<map>
#include"GnssStruct.h"
#include"TimeStruct.h"
#include"TimeConvert.h"
#include"TimeStruct.h"
#include"mathformular.h"
#include<iomanip>
#include<vector>

using namespace std;
//using namespace Eigen;


struct ClockData {
	ClockData() :clockBias(0.0), clockDrift(0.0) {}
	double clockBias;
	double clockDrift;
};

enum class SatelliteSystem
{
	UNKNOWN = 0,
	GPS,
	GLONASS,
	GALILEO,
	BDS,
	QZSS,

};


struct PosVel {
	PosVel(Eigen::Matrix<double, 1, 3> _pos, Eigen::Matrix<double, 1, 3> _vel) :pos(_pos), vel(_vel) {}
	PosVel() {}

	Eigen::Matrix<double, 1, 3>  pos;
	//pos << 0.0,0.0,0.0;
	Eigen::Matrix<double, 1, 3> vel;
};


class SP3Reader {
public:
	SP3Reader();
	~SP3Reader();

	void LoadSP3File(const string& filename)noexcept(false);          //read SP3 file
	void LoadSP3Data(fstream& strm);



	//Xvt getXvt(const SatID& sat, CommonTime& time);

	PosVel getPosVel(const SatID& sat, CommonTime& time);


	//void LoadSP3Header(fstream &strm);                   //sp3 head
				  //get  epoch and xyz of  specified satellite
				  //get satellite and xyz of spicified epoch
				 //get all epoch times
				  //lagrange interpollation

	void testPos() const {
		if (SatPositionData.empty()) {
			cout << "No position data loaded!" << endl;
			return;
		}
		else {
			cout << "SatPositionData.size()=" << SatPositionData.size() << endl;
		}
	}
	void testClk()const {
		if (SatClockData.empty())
		{
			cout << "no clock data loaded" << endl;
		}
		else {
			cout << "SatClockData.size()=" << SatClockData.size() << endl;
		}
	}
	/*void printmap() {

		for (auto& a : SatPositionData1) {
			cout << a.first.m_day << "   " << a.first.m_sod << endl;
			for (auto& b : a.second) {
				cout << b.first.system << b.first.ID << "(" << b.second.x() << "," << b.second.y() <<","<<b.second.z() <<")" << endl;
			}
			cout << endl;
		}
	}*/





	void printPosmap() {

		ofstream file("output.txt");  //    ļ 
		cout << fixed;


		for (auto& a : SatPositionData1) {
			//          ̨
			cout << std::setprecision(10) << a.first.m_day << "   " << a.first.m_sod << endl;
			// ͬʱ      ļ 
			file << a.first.m_day << "   " << a.first.m_sod << endl;

			for (auto& b : a.second) {
				cout << b.first.system << b.first.ID
					<< "(" << b.second.x() << ","
					<< b.second.y() << "," << b.second.z() << ")";

				file << b.first.system << b.first.ID
					<< "(" << b.second.x() << ","
					<< b.second.y() << "," << b.second.z() << ")" << endl;
			}
			//cout << endl;
			//file << endl;
		}

		file.close();  //  ر  ļ 
	}


	string line;
	SatID sat;

	map < CommonTime, map<SatID, Eigen::Matrix<double, 1, 3>>> SatPositionData1;

	map < SatID, map<CommonTime, Eigen::Matrix<double, 1, 3>>> SatPositionData;
	map < SatID, map<CommonTime, double>> SatClockData;
	TimeSystem timesystem;
	CommonTime currentEpoch;




};




