#pragma once
#include<iostream>
#include<string>
#include"TimeStruct.h"


//strung system+int ID
struct SatID
{
	string system;
	int ID;
	SatID() :system(" "), ID(-1) {}
	SatID(string satStr) :system(satStr.substr(0, 1)), ID(stoi(satStr.substr(1, 2))) {}

	bool operator<(const SatID& other) const {
		if (this->system != other.system)
			return this->system < other.system;
		return this->ID < other.ID;
	}


};





class Xvt {

};