#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>

#define ABS(x) (((x) > 0) ? (x) : -(x))

#include<iostream>
using namespace std;

static unsigned long long seed = 5;
static int pseudo_rand(void)
{
	seed = seed * 25214903917ULL + 11ULL;
	return (seed >> 16) & 0x3fffffff;
}

static const int TC = 5;

static const int GRID_SIZE = 1'000'000;
static const int MAX_ICECREAM_TRUCK = 100;
static const int MAX_CUSTOMERS = 10'000;

static const long long PENALTY = 10'000'000'000'000LL;

struct Coordinate
{
	int y, x;

	int operator-(Coordinate& C)
	{
		return ABS(C.x - x) + ABS(C.y - y);
	}
};

struct Customer
{
	Coordinate Start;
	Coordinate End;
};

extern void Implement(int, int, Coordinate[], int, Customer[]);

static int TruckCnt;
static Coordinate TruckList[MAX_ICECREAM_TRUCK];
static Coordinate TruckList_bak[MAX_ICECREAM_TRUCK];

static int CustomerCnt;
static Customer CustomerList[MAX_CUSTOMERS];
static Customer CustomerList_bak[MAX_CUSTOMERS];

static int isServed[MAX_CUSTOMERS];

static int EatingOrder[MAX_ICECREAM_TRUCK][MAX_CUSTOMERS];
static int EatingOrderSize[MAX_ICECREAM_TRUCK];

static long long HAPPINESS = 0;

bool Assign_Customer_To_Truck(int TruckID, int CustomerSize, int CustomerIDs[])
{
	if (TruckID < 0 || TruckID >= TruckCnt)
		return false;

	if (CustomerSize < 0 || CustomerSize > MAX_CUSTOMERS)
		return false;

	for (int i = 0; i < CustomerSize; i++)
	{
		if (CustomerIDs[i] < 0 || CustomerIDs[i] >= CustomerCnt)
			return false;
	}

	for (int i = 0; i < CustomerSize; i++)
	{
		EatingOrder[TruckID][i] = CustomerIDs[i];
	}
	EatingOrderSize[TruckID] = CustomerSize;

	return true;
}

static void Generate_Data()
{
	TruckCnt = pseudo_rand() % 50 + 51;
	CustomerCnt = pseudo_rand() % 5000 + 5001;

	for (int i = 0; i < TruckCnt; i++)
	{
		TruckList[i].y = TruckList_bak[i].y = pseudo_rand() % GRID_SIZE;
		TruckList[i].x = TruckList_bak[i].x = pseudo_rand() % GRID_SIZE;
		EatingOrderSize[i] = 0;
	}

	for (int i = 0; i < CustomerCnt; i++)
	{
		CustomerList[i].Start.y = CustomerList_bak[i].Start.y = pseudo_rand() % GRID_SIZE;
		CustomerList[i].Start.x = CustomerList_bak[i].Start.x = pseudo_rand() % GRID_SIZE;
		CustomerList[i].End.y = CustomerList_bak[i].End.y = pseudo_rand() % GRID_SIZE;
		CustomerList[i].End.x = CustomerList_bak[i].End.x = pseudo_rand() % GRID_SIZE;
		isServed[i] = 0;
	}
}


static bool Calculate_SCORE()
{
	long long TC_SCORE = 0;
	int rem_Score_ = 0;
	for (int i = 0; i < TruckCnt; i++)
	{
		Coordinate driverPos = TruckList[i];
		long long score = 0;
		long long reScore = 0;
		for (int j = 0; j < EatingOrderSize[i]; j++)
		{
			int passengerID = EatingOrder[i][j];
			Coordinate pickUp = CustomerList[passengerID].Start;
			Coordinate dropOff = CustomerList[passengerID].End;

			if (isServed[passengerID] == 1)
				return false;

			score += ((pickUp - driverPos) + (dropOff - pickUp));
			reScore = (dropOff - pickUp);
			driverPos = dropOff;

			isServed[passengerID] = 1;
		}
		if (TC_SCORE < score) {
			rem_Score_ = reScore;
			TC_SCORE = score;
		}
	}

	for (int i = 0; i < CustomerCnt; i++)
	{
		if (isServed[i] == 0)
			return false;
	}

	HAPPINESS += TC_SCORE;
	return true;
}

int main()
{
	setbuf(stdout, NULL);

	for (int tc = 0; tc < TC; tc++)
	{
		Generate_Data();
		Implement(GRID_SIZE, TruckCnt, TruckList_bak, CustomerCnt, CustomerList_bak);

		if (Calculate_SCORE() == false)
		{
			HAPPINESS = PENALTY;
			break;
		}
	}

	cout << HAPPINESS << endl;

	if (HAPPINESS <= 435'000'000)
		printf("PASS\n");
	else
		printf("FAIL\n");

	//printf("SCORE: %lld\n", HAPPINESS);
	return 0;
}