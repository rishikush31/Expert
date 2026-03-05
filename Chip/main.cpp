
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif


#include<iostream>
#include<stdio.h>
using namespace std;

#include <stdio.h>
#include<stdlib.h>

static unsigned long long seed = 5;

static int pseudo_rand(void)
{
	seed = seed * 25214903917ULL + 11ULL;
	return (seed >> 16) & 0x3fffffff;
}

/* These constant variables will NOT be changed */
#define CHIP_SIZE      1024 // 10
#define MAX_CELLS      512 // 9
#define MAX_CELL_SIZE  32  // 5
#define MAX_PATHS      128 // 7
#define MAX_PATH_LEN   16  // 4
#define MAX_NET        32 // 5
#define MAX_PIN        32  // 5 
#define MAX_TIMESPEC   32  // 5

#define PENALTY        100000000000LL

typedef struct {
	int toCell;
	int pinCount;
} Net;

typedef struct {
	int x, y;
	int width, height;
	int netCount;
	Net nets[MAX_NET];
} Cell;

typedef struct {
	int length;
	int cells[MAX_PATH_LEN];
	int timeSpec;
} Path;

static Cell gCells[MAX_CELLS], gOrgCells[MAX_CELLS];
static Path gPaths[MAX_PATHS];
static int gCellCount, gPathCount;
static long long gTotalCost;
//////////////////////////////////////////

void deploy(int cellIndex, const Cell &cell)
{
	gTotalCost += PENALTY;

	if (cellIndex < 0 || cellIndex >= gCellCount ||
		cell.netCount <= 0 || cell.netCount > MAX_NET) {
		cout << "Wrong cell index" << endl;
		return;
	}

	if (cell.netCount < gOrgCells[cellIndex].netCount ||
		cell.width != gOrgCells[cellIndex].width ||
		cell.height != gOrgCells[cellIndex].height) {
		cout << "netcount less or widht height issue" << endl;
		return;
	}

	if (cell.x < 0 || cell.x >= CHIP_SIZE ||
		cell.y < 0 || cell.y >= CHIP_SIZE ||
		cell.x + gOrgCells[cellIndex].width > CHIP_SIZE ||
		cell.y + gOrgCells[cellIndex].height > CHIP_SIZE) {
		cout << "cellindex of range issue" << endl;
		return;
	}

	int pinCount = 0;
	for (int ni = 0; ni < cell.netCount; ni++) {
		if (ni < gOrgCells[cellIndex].netCount) {
			if (cell.nets[ni].toCell != gOrgCells[cellIndex].nets[ni].toCell ||
				cell.nets[ni].pinCount < gOrgCells[cellIndex].nets[ni].pinCount) {
				cout << "placement issue" << endl;
				return;
			}
		}
		else {
			if (cell.nets[ni].toCell < 0 ||
				cell.nets[ni].toCell >= gCellCount ||
				cell.nets[ni].pinCount <= 0){
				cout << "oyt" << endl;
				return;
		}
		}
		pinCount += cell.nets[ni].pinCount;
		if (pinCount > MAX_PIN) { 
			cout << "PC" << endl;
			return; }
	}
	gCells[cellIndex] = cell;
	gTotalCost -= PENALTY;
}

/////////////////////////////////////////
#define ABS(x) ((x) >= 0 ? (x) : -(x))

static int cellDistance(int a, int b)
{
	int x1 = gCells[a].x + gCells[a].width / 2;
	int y1 = gCells[a].y + gCells[a].height / 2;
	int x2 = gCells[b].x + gCells[b].width / 2;
	int y2 = gCells[b].y + gCells[b].height / 2;

	return (ABS(x1 - x2) + ABS(y1 - y2));
}

static long long wireLengthCost()
{
	long long cost = 0;

	for (int ci = 0; ci < gCellCount; ci++)
		for (int ni = 0; ni < gCells[ci].netCount; ni++)
			cost += cellDistance(ci, gCells[ci].nets[ni].toCell) * gCells[ci].nets[ni].pinCount;

	return cost;
}

static long long pathTimingCost()
{
	long long cost = 0;

	for (int pi = 0; pi < gPathCount; pi++) {
		double delay = 0.0;
		for (int ci = 0; ci < gPaths[pi].length - 1; ci++) {

			//??
			int from = gPaths[pi].cells[ci];
			int to = gPaths[pi].cells[ci + 1];

			int ni;
			for (ni = 0; ni < gCells[from].netCount; ni++)
				if (to == gCells[from].nets[ni].toCell)
					break;
			if (ni == gCells[from].netCount) {
				cout << "Connection issue" << endl;
				return PENALTY;
			}

			delay += cellDistance(from, to) / (double)gCells[from].nets[ni].pinCount;
		}
		if (delay > gPaths[pi].timeSpec)
			cost += (long long)(100 * (delay - gPaths[pi].timeSpec));
	}
	return cost;
}

static void init()
{
	gCellCount = MAX_CELLS / 2 + pseudo_rand() % (MAX_CELLS / 2);

	for (int ci = 0; ci < gCellCount; ci++) {
		gOrgCells[ci].width = MAX_CELL_SIZE / 4 + pseudo_rand() % (MAX_CELL_SIZE - MAX_CELL_SIZE / 4);
		gOrgCells[ci].height = MAX_CELL_SIZE / 4 + pseudo_rand() % (MAX_CELL_SIZE - MAX_CELL_SIZE / 4);

		int netCount = 2 + pseudo_rand() % (MAX_NET / 16) * 2;
		for (int ni = 0; ni < netCount; ni += 2) {
			gOrgCells[ci].nets[ni].toCell = (ci - ni - 1 + gCellCount) % gCellCount;
			gOrgCells[ci].nets[ni].pinCount = 1;
			gOrgCells[ci].nets[ni + 1].toCell = (ci + ni + 1) % gCellCount;
			gOrgCells[ci].nets[ni + 1].pinCount = 1;
		}
		gOrgCells[ci].netCount = netCount;

		gOrgCells[ci].x = gOrgCells[ci].y = -1;
		gCells[ci] = gOrgCells[ci];
	}

	gPathCount = MAX_PATHS / 2 + pseudo_rand() % (MAX_PATHS / 2);

	for (int pi = 0; pi < gPathCount; pi++) {
		gPaths[pi].length = MAX_PATH_LEN / 2 + pseudo_rand() % (MAX_PATH_LEN / 2);
		gPaths[pi].timeSpec = 0;
		for (int ci = 0; ci < gPaths[pi].length; ci++) {
			gPaths[pi].cells[ci] = pseudo_rand() % gCellCount;
			if (ci > 0 && gPaths[pi].cells[ci - 1] == gPaths[pi].cells[ci])
				ci--;
			else
				gPaths[pi].timeSpec += 1 + pseudo_rand() % MAX_TIMESPEC;
		}
	}
}

#define isOverlap(a,b)  !(((a).x + (a).width <= (b).x) || ((b).x + (b).width <= (a).x) ||  ((a).y + (a).height <= (b).y) || ((b).y + (b).height <= (a).y) )

static bool verify()
{
	for (int ci = 0; ci < gCellCount - 1; ci++)
		for (int cj = ci + 1; cj < gCellCount; cj++)
			if (isOverlap(gCells[ci], gCells[cj])) {
				cout << "Overlaps" << endl;
				return false;
			}
	return true;
}

extern void process(int cellCount, const Cell cells[], int pathCount, const Path paths[]);

int main(void) {

	//setbuf(stdout, NULL);
	freopen("input.txt", "r", stdin);

	int TC = 1;
	scanf("%d", &TC);

	gTotalCost = 0;
	for (int tc = 0; tc < TC; tc++) {
		seed = 1;
		scanf("%llu", &seed);

		init();
		process(gCellCount, gCells, gPathCount, gPaths);

		if (!verify()) {
			cout << "Verification issue" << endl;
			gTotalCost = PENALTY;
			break;
		}

        int W = wireLengthCost();
        int P = pathTimingCost();

		gTotalCost += (W + P);
		if (gTotalCost > PENALTY) {
			gTotalCost = PENALTY;
			break;
		}

		cout << W << " " << P << " " << W+P << endl;
	}
	long long SCORE = gTotalCost;
	printf("SCORE: %lld\n", SCORE);
	return 0;
}

//--------------------------------------------------
