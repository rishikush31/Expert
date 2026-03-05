#define CHIP_SIZE 1024   // 10
#define MAX_CELLS 512    // 9
#define MAX_CELL_SIZE 32 // 5
#define MAX_PATHS 128    // 7
#define MAX_PATH_LEN 16  // 4
#define MAX_NET 32       // 5
#define MAX_PIN 32       // 5
#define MAX_TIMESPEC 32
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define PENALTY 100000000000LL

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef struct
{
    int toCell;
    int pinCount;
} Net;

typedef struct
{
    int x, y;
    int width, height;
    int netCount;
    Net nets[MAX_NET];
} Cell;

typedef struct
{
    int length;
    int cells[MAX_PATH_LEN];
    int timeSpec;
} Path;

extern void deploy(int cellIndex, const Cell &cell);

int cellCount, pathCount;
Path paths[MAX_PATHS];
Cell cells[MAX_CELLS];
int marked[MAX_CELLS];
int chip[CHIP_SIZE][CHIP_SIZE];
int vis[CHIP_SIZE][CHIP_SIZE];

int address[2];
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};
int curr = 0;
int pins[MAX_CELLS];
int PathTimingCost[MAX_PATHS];

static int cellDistance(int a, int b)
{
    int x1 = cells[a].x + cells[a].width / 2;
    int y1 = cells[a].y + cells[a].height / 2;
    int x2 = cells[b].x + cells[b].width / 2;
    int y2 = cells[b].y + cells[b].height / 2;

    return (ABS(x1 - x2) + ABS(y1 - y2));
}

bool canPlace(int x, int y, int ci)
{
    for (int i = x; i < x + cells[ci].width; i++)
    {
        for (int j = y; j < y + cells[ci].height; j++)
        {
            if (chip[i][j])
                return false;
        }
    }
    return true;
}

void place(int x, int y, int ci)
{
    cells[ci].x = x;
    cells[ci].y = y;

    for (int i = x; i < x + cells[ci].width; i++)
    {
        for (int j = y; j < y + cells[ci].height; j++)
        {
            chip[i][j] = 1;
        }
    }
}

void findClosest(int x, int y, int ci)
{
    curr++;
    vector<vector<int>> vp;
    vector<vector<int>> temp;
    temp.push_back({x, y});
    vis[x][y] = curr;

    while (temp.size())
    {

        vp = temp;
        temp.clear();

        while (vp.size())
        {
            int X = vp.back()[0];
            int Y = vp.back()[1];
            vp.pop_back();

            for (int i = 0; i < 4; i++)
            {
                int nx = X + dx[i];
                int ny = Y + dy[i];
                if (nx >= 0 && ny >= 0 && nx < CHIP_SIZE && ny < CHIP_SIZE && vis[nx][ny] < curr)
                {
                    if (canPlace(nx, ny, ci))
                    {
                        address[0] = nx;
                        address[1] = ny;
                        return;
                    }
                    vis[nx][ny] = curr;
                    temp.push_back({nx, ny});
                }
            }
        }
    }

    cout << "Not found" << endl;
}

static long long wireCost(int ci, int cj, int pc)
{
    long long cost = 0;
    cost += cellDistance(ci, cj) * pc;
    return cost;
}

static long long singlePathTimingCost(const Path &p)
{
    double delay = 0.0;

    for (int ci = 0; ci < p.length - 1; ci++)
    {
        int from = p.cells[ci];
        int to = p.cells[ci + 1];

        int ni;
        for (ni = 0; ni < cells[from].netCount; ni++)
            if (to == cells[from].nets[ni].toCell)
                break;

        if (ni == cells[from].netCount)
        {
            // path broken → huge penalty
            return PENALTY;
        }

        delay += cellDistance(from, to) / (double)cells[from].nets[ni].pinCount;
    }

    if (delay > p.timeSpec)
        return (long long)(100 * (delay - p.timeSpec));
    return 0;
}

const int MID = 1024 / 2;

void process(int _cellCount, const Cell _cells[], int _pathCount, const Path _paths[])
{

    //-----------init-----------------------------------------------
    cellCount = _cellCount;
    pathCount = _pathCount;
    curr = 0;
    for (int i = 0; i < CHIP_SIZE; i++)
    {
        for (int j = 0; j < CHIP_SIZE; j++)
        {
            chip[i][j] = 0;
            vis[i][j] = 0;
        }
    }
    for (int i = 0; i < cellCount; i++)
    {
        marked[i] = 0;
        cells[i] = _cells[i];
    }
    for (int i = 0; i < pathCount; i++)
    {
        paths[i] = _paths[i];
    }
    //-----------------------------------------------------------

    // connect unconnected u-v
    for (int pi = 0; pi < pathCount; pi++)
    {

        int ni = 0;
        int prev = paths[pi].cells[0];

        for (int ci = 0; ci < paths[pi].length - 1; ci++)
        {

            int from = paths[pi].cells[ci];
            int to = paths[pi].cells[ci + 1];

            int ni;
            for (ni = 0; ni < cells[from].netCount; ni++)
                if (to == cells[from].nets[ni].toCell)
                    break;
            if (ni == cells[from].netCount)
            {
                cells[from].nets[ni].pinCount = 2;
                cells[from].nets[ni].toCell = to;
                cells[from].netCount++;
            }
        }
    }

    // sort path index according to timespec
    vector<int> pathIndex;
    for (int i = 0; i < pathCount; i++)
        pathIndex.push_back(i);

    for (int i = 0; i < pathCount; i++)
        for (int j = i + 1; j < pathCount; j++)
            if (paths[i].timeSpec > paths[j].timeSpec)
                swap(pathIndex[i], pathIndex[j]);

    // place element according to path
    for (int i = 0; i < pathCount; i++)
    {
        // continue;
        int pi = pathIndex[i];

        int p_x = MID;
        int p_y = MID;

        for (int ci = 0; ci < paths[pi].length; ci++)
        {
            if (!marked[paths[pi].cells[ci]])
            {
                findClosest(p_x, p_y, paths[pi].cells[ci]);

                place(address[0], address[1], paths[pi].cells[ci]);

                marked[paths[pi].cells[ci]] = 1;
            }

            p_x = cells[paths[pi].cells[ci]].x ;
            p_y = cells[paths[pi].cells[ci]].y ;
        }
    }

    // placed currently unplaced element
    for (int i = 0; i < cellCount; i++)
    {
        if (!marked[i])
        {
            findClosest(MID, MID, i);

            int x = address[0];
            int y = address[1];

            place(x, y, i);

            marked[i] = 1;
        }
    }

    // calc pinC for each cell
    for (int ci = 0; ci < cellCount; ci++)
    {
        int pinC = 0;
        for (int ni = 0; ni < cells[ci].netCount; ni++)
        {
            pinC += cells[ci].nets[ni].pinCount;
        }
        pins[ci] = pinC;
    }

    int cnt = 7;

    // optimise linearly
    /*
    while (cnt--) {
        for (int i = 0; i < pathCount; i++) {
            int pi = i;
            int min_cs = 0;

            for (int j = 0; j < paths[pi].length - 1; j++) {

                int ci = paths[pi].cells[j];
                int cj = paths[pi].cells[j + 1];

                if (pins[ci] + 1 > MAX_PIN)
                    continue;

                int ni;
                for (ni = 0; ni < cells[ci].netCount; ni++)
                    if (cj == cells[ci].nets[ni].toCell)
                        break;

                int pc = cells[ci].nets[ni].pinCount;

                int old = wireCost(ci, cj, pc) + pathTimingCost();
                cells[ci].nets[ni].pinCount++;
                int nw = wireCost(ci, cj, pc + 1) + pathTimingCost();
                // cout << nw << " " << old << endl;
                if (nw < old) {
                    pins[ci]++;
                }
                else {
                    cells[ci].nets[ni].pinCount--;
                }

            }

        }
    }
    */

    while (cnt--)
    {
        for (int i = 0; i < pathCount; i++)
        {
            int pi = pathIndex[pathCount - i - 1];
            int nums = paths[pi].length;
            while (nums--)
            {

                int min_cs = 0;
                int cx = -1;
                int nx = -1;
                for (int j = 0; j < paths[pi].length - 1; j++)
                {

                    int ci = paths[pi].cells[j];
                    int cj = paths[pi].cells[j + 1];

                    if (pins[ci] + 1 > MAX_PIN)
                        continue;

                    int ni;
                    for (ni = 0; ni < cells[ci].netCount; ni++)
                        if (cj == cells[ci].nets[ni].toCell)
                            break;

                    int pc = cells[ci].nets[ni].pinCount;

                    int old = wireCost(ci, cj, pc) + singlePathTimingCost(paths[pi]);
                    cells[ci].nets[ni].pinCount++;
                    int nw = wireCost(ci, cj, pc + 1) + singlePathTimingCost(paths[pi]);
                    cells[ci].nets[ni].pinCount--;
                    // cout << nw << " " << old << endl;
                    if (nw < old and old - nw > min_cs)
                    {
                        min_cs = old - nw;
                        cx = ci;
                        nx = ni;
                    }
                }
                if (min_cs > 0 and nx != -1 and cx != -1)
                {
                    cells[cx].nets[nx].pinCount++;
                    pins[cx]++;
                }
            }
        }
    }

    // deploy

    for (int i = 0; i < cellCount; i++)
    {
        deploy(i, cells[i]);
    }

    return;
}
