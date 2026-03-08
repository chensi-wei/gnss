#include<iostream>
#include"SP3Store.h"
using namespace std;

int main() {

	SP3Reader sp3reader;
	string sp3filename = "D:\\Desktop\\gnssLab-2.4(summer\\data\\WUM0MGXFIN_20250010000_01D_05M_ORB.SP3";
	sp3reader.LoadSP3File(sp3filename);
	//sp3reader.testPos();
	//sp3reader.printPosmap();*/


	SatID sat = SatID("G02");
	CivilTime t1 = CivilTime(2025, 1, 1, 0, 7, 0.0);
	CommonTime t = CivilTime2CommonTime(t1);
	PosVel posvel = sp3reader.getPosVel(sat, t);
	cout << "G02在2025年1月1日0时" << t1.minute << "分0秒的位置为:" << posvel.pos << endl
		<< "速度为：" << posvel.vel << endl;


	cout << "nofuckingfaults";
	return 0;
}