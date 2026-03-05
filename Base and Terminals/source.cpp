#include <iostream>
using namespace std;

#define ABS(x) (((x) < 0) ? (-(x)) : (x))
extern int get_distance(int y1, int x1, int y2, int x2);

static const int WORLD_SIZE = 50;
static const int NUM_BASE = 50;
static const int BASE_CAPACITY = 75;
static const int NUM_TERMINAL = 2'500;
static const int DIR_NUM = 10;

static int base_y[NUM_BASE];
static int base_x[NUM_BASE];

static int base_range[NUM_BASE];
static int base_count[NUM_BASE];

static int terminal_y[NUM_TERMINAL];
static int terminal_x[NUM_TERMINAL];

static int terminal_move_direction[NUM_TERMINAL];
static int terminal_to_base[NUM_TERMINAL];

static const int dy[DIR_NUM] = {1, 0, 0, 0, 0, -1, 0, 0, 0, 0};
static const int dx[DIR_NUM] = {0, 0, 1, 0, 0, 0, 0, -1, 0, 0};
// 0 1 2 5 7

int DX1 = 9, DX2 = 9;

struct Base
{
    int x;
    int y;
    int cap;
    int id;

    bool operator<=(Base &Temp)
    {

        int r1 = x / DX1, r2 = Temp.x / DX1;
        int c1 = y / DX1, c2 = Temp.y / DX1;

        if (r1 == r2)
        {
            if (c1 == c2)
            {

                if (x == Temp.x)
                    return y <= Temp.y;
                return x <= Temp.x;
            }
            return c1 <= c2;
        }

        return r1 <= r2;

        // return (x + y) <= (Temp.x + Temp.y);

        if (x == Temp.x)
            return y <= Temp.y;
        return x <= Temp.x;
    }

    bool operator>(Base &Temp)
    {

        int r1 = x / DX1, r2 = Temp.x / DX1;
        int c1 = y / DX1, c2 = Temp.y / DX1;

        if (r1 == r2)
        {
            if (c1 == c2)
            {

                if (x == Temp.x)
                    return y > Temp.y;
                return x > Temp.x;
            }
            return c1 > c2;
        }

        return r1 > r2;

        // return (x + y) > (Temp.x + Temp.y);

        if (x == Temp.x)
            return y > Temp.y;

        return x > Temp.x;
    }
};

struct Terminal
{
    int x;
    int y;
    int dir;
    int id;

    bool operator<=(Terminal &Temp)
    {

        int r1 = x / DX2, r2 = Temp.x / DX2;
        int c1 = y / DX2, c2 = Temp.y / DX2;

        if (r1 == r2)
        {
            if (c1 == c2)
            {

                if (x == Temp.x)
                    return y <= Temp.y;
                return x <= Temp.x;
            }
            return c1 <= c2;
        }

        return r1 <= r2;

        // return (x + y) <= (Temp.x + Temp.y);

        if (x == Temp.x)
            return y <= Temp.y;

        return x <= Temp.x;
    }

    bool operator>(Terminal &Temp)
    {

        int r1 = x / DX2, r2 = Temp.x / DX2;
        int c1 = y / DX2, c2 = Temp.y / DX2;

        if (r1 == r2)
        {
            if (c1 == c2)
            {

                if (x == Temp.x)
                    return y > Temp.y;
                return x > Temp.x;
            }
            return c1 > c2;
        }

        return r1 > r2;

        // return (x + y) > (Temp.x + Temp.y);

        if (x == Temp.x)
            return y > Temp.y;

        return x > Temp.x;
    }
};

int max(int x, int y)
{
    if (x < y)
        return y;
    return x;
}

Terminal Terminals[NUM_TERMINAL];
Base Bases[NUM_BASE];

void Sort_Terminals(int first, int last)
{
    int pivot;
    int i;
    int j;
    Terminal temp;

    if (first < last)
    {
        pivot = first;
        i = first;
        j = last;

        while (i < j)
        {
            while (Terminals[i] <= Terminals[pivot] && i < last)
            {
                i++;
            }
            while (Terminals[j] > Terminals[pivot])
            {
                j--;
            }
            if (i < j)
            {
                temp = Terminals[i];
                Terminals[i] = Terminals[j];
                Terminals[j] = temp;
            }
        }

        temp = Terminals[pivot];
        Terminals[pivot] = Terminals[j];
        Terminals[j] = temp;

        Sort_Terminals(first, j - 1);
        Sort_Terminals(j + 1, last);
    }
}

void Sort_Bases(int first, int last)
{
    int pivot;
    int i;
    int j;
    Base temp;

    if (first < last)
    {
        pivot = first;
        i = first;
        j = last;

        while (i < j)
        {
            while (Bases[i] <= Bases[pivot] && i < last)
            {
                i++;
            }
            while (Bases[j] > Bases[pivot])
            {
                j--;
            }
            if (i < j)
            {
                temp = Bases[i];
                Bases[i] = Bases[j];
                Bases[j] = temp;
            }
        }

        temp = Bases[pivot];
        Bases[pivot] = Bases[j];
        Bases[j] = temp;

        Sort_Bases(first, j - 1);
        Sort_Bases(j + 1, last);
    }
}

void init(int Base_y[], int Base_x[])
{
    for (int i = 0; i < NUM_BASE; i++)
    {

        base_x[i] = Base_x[i];
        base_y[i] = Base_y[i];

        base_range[i] = 0;
        base_count[i] = 0;

        Bases[i].id = i;
        Bases[i].x = base_x[i];
        Bases[i].y = base_y[i];
    }

    Sort_Bases(0, NUM_BASE - 1);

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        terminal_x[i] = -1;
        terminal_y[i] = -1;
        terminal_move_direction[i] = -1;
        terminal_to_base[i] = -1;

        Terminals[i].id = i;
        Terminals[i].y = terminal_y[i];
        Terminals[i].x = terminal_x[i];
    }
}

//----------------------------------------------------------------------------------------------------------------

void calc_dir(int ix, int x, int y)
{

    if (terminal_x[ix] == x and terminal_y[ix] == y)
    {

        if ((x <= 1 or x >= WORLD_SIZE - 2) and (y <= 1 or y >= WORLD_SIZE - 2))
        {
            terminal_move_direction[ix] = 10;
        }
        else if (x <= 1 or x >= WORLD_SIZE - 2)
        {
            if (x <= 1)
                terminal_move_direction[ix] = 7;
            else
                terminal_move_direction[ix] = 2;
        }
        else if (y <= 1 or y >= WORLD_SIZE - 2)
        {
            if (y <= 1)
                terminal_move_direction[ix] = 5;
            else
                terminal_move_direction[ix] = 0;
        }
        else
        {
            // idle postition
            terminal_move_direction[ix] = 1;
        }
    }
    else
    {

        for (int i = 0; i < 10; i++)
        {

            if (terminal_x[ix] + dx[i] * 2 == x and terminal_y[ix] + dy[i] * 2 == y)
            {
                terminal_move_direction[ix] = i;
                return;
            }
        }
    }
}

int out[NUM_TERMINAL];

int get_dist_with_dist(int i, int j, int direc)
{

    int curr_x = terminal_x[i], curr_y = terminal_y[i];

    int min_dist = get_distance(base_y[j], base_x[j], curr_y, curr_x);

    for (int times = 0; times < 2; times++)
    {

        int dir = direc;
        if (dy[dir] != 0 or dx[dir] != 0)
        {
            if (curr_y + dy[dir] < 0 || curr_x + dx[dir] < 0 || curr_y + dy[dir] >= WORLD_SIZE || curr_x + dx[dir] >= WORLD_SIZE)
                dir = (dir + 5) % DIR_NUM;
        }

        curr_y += dy[dir];
        curr_x += dx[dir];

        min_dist = max(min_dist, get_distance(base_y[j], base_x[j], curr_y, curr_x));
    }

    return min_dist;
}

int dist[NUM_TERMINAL][NUM_BASE];

int get_dist_for_base(int i, int j)
{

    // get maxdistance from every possible option of this point
    int range = base_range[j];
    if (terminal_move_direction[i] >= 0 and terminal_move_direction[i] < 10)
    {

        // handle fixed distance case
        return get_dist_with_dist(i, j, terminal_move_direction[i]);
    }

    // if dir == -1
    if (terminal_move_direction[i] == -1)
    {
        int res = get_dist_with_dist(i, j, 0);
        res = max(res, get_dist_with_dist(i, j, 1));
        res = max(res, get_dist_with_dist(i, j, 2));
        res = max(res, get_dist_with_dist(i, j, 5));
        res = max(res, get_dist_with_dist(i, j, 7));
        return res;
    }

    // dir == 10
    int dir1 = (terminal_x[i] <= 1 ? 7 : 2);
    int dir2 = (terminal_y[i] <= 1 ? 5 : 0);

    int res = get_dist_with_dist(i, j, dir1);
    res = max(res, get_dist_with_dist(i, j, dir2));
    return res;
}

void solve1(int Terminal_y[], int Terminal_x[], int Base_range[], int Terminal_to_base[])
{

    // check for directions
    for (int i = 0; i < NUM_TERMINAL; i++)
    {

        if (terminal_x[i] == -1)
        {
            // fisrt time
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
        else if (terminal_move_direction[i] == -1)
        {

            calc_dir(i, Terminal_x[i], Terminal_y[i]);
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
        else
        {
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
    }

    /*
    for (int i = 0; i < NUM_TERMINAL; i++) {
        Terminals[i].x = terminal_x[Terminals[i].id];
        Terminals[i].y = terminal_y[Terminals[i].id];
    }
    Sort_Terminals(0, NUM_TERMINAL - 1);
    */

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        for (int j = 0; j < NUM_BASE; j++)
        {
            dist[i][j] = get_dist_for_base(i, j);
        }
    }

    // mark out of bound terminals out for bases
    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        int base = terminal_to_base[i];
        if (base == -1 or dist[i][base] > base_range[base])
        {
            out[i] = 1;
            terminal_to_base[i] = -1;
        }
    }

    // redo the size of bases to optimal
    for (int i = 0; i < NUM_BASE; i++)
    {
        base_range[i] = 0;
        base_count[i] = 0;
    }

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        int base = terminal_to_base[i];
        if (base != -1)
        {
            base_range[base] = max(base_range[base], dist[i][base]);
            base_count[base]++;
        }
    }

    for (int i = 0; i < NUM_TERMINAL; i++)
    {

        if (out[i] == 0)
            continue;

        int base = 0;
        int min_dis = 1e9;

        for (int j = 0; j < NUM_BASE; j++)
        {

            int dist_ = dist[i][j];

            if (dist_ - base_range[j] < min_dis and base_count[j] < BASE_CAPACITY)
            {
                min_dis = dist_ - base_range[j];
                base = j;
            }
        }

        // cout << i << " " << base << endl;
        // update base
        base_count[base]++;
        base_range[base] = max(base_range[base], dist[i][base]);
        terminal_to_base[i] = base;
        out[i] = 0;
    }

    // Answer back
    for (int i = 0; i < NUM_BASE; i++)
    {
        Base_range[i] = base_range[i];
    }

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        Terminal_to_base[i] = terminal_to_base[i];
        // cout << terminal_to_base[i] << " ";
    }
    // cout << endl;
}

//-----------------------------------------------------------------------------------------------------------------

int elements[NUM_BASE][75];

void solve2(int Terminal_y[], int Terminal_x[], int Base_range[], int Terminal_to_base[])
{

    // check for directions
    for (int i = 0; i < NUM_TERMINAL; i++)
    {

        if (terminal_x[i] == -1)
        {
            // fisrt time
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
        else if (terminal_move_direction[i] == -1)
        {

            calc_dir(i, Terminal_x[i], Terminal_y[i]);
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
        else
        {
            terminal_x[i] = Terminal_x[i];
            terminal_y[i] = Terminal_y[i];
        }
    }

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        Terminals[i].x = terminal_x[Terminals[i].id];
        Terminals[i].y = terminal_y[Terminals[i].id];
    }
    Sort_Terminals(0, NUM_TERMINAL - 1);

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        for (int j = 0; j < NUM_BASE; j++)
        {
            dist[i][j] = get_dist_for_base(i, j);
        }
    }

    // redo the size of bases to optimal
    for (int i = 0; i < NUM_BASE; i++)
    {
        base_range[i] = 0;
        base_count[i] = 0;
    }

    for (int ix = 0; ix < NUM_TERMINAL; ix++)
    {

        int i = Terminals[ix].id;
        int base = 0;
        int min_dis = 1e9;

        for (int jx = 0; jx < NUM_BASE; jx++)
        {

            int j = Bases[jx].id;

            int dist_ = dist[i][j];

            if (dist_ - base_range[j] < min_dis and base_count[j] < BASE_CAPACITY)
            {
                min_dis = dist_ - base_range[j];
                base = j;
            }
        }

        // cout << i << " " << base << endl;
        // update base
        elements[base][base_count[base]] = i;
        base_count[base]++;
        base_range[base] = max(base_range[base], dist[i][base]);
        terminal_to_base[i] = base;
        out[i] = 0;
    }

    auto undo = [&](int i, int j)
    {
        for (int ix = 0; ix < base_count[j]; ix++)
        {

            if (elements[j][ix] == i)
            {

                for (int jx = ix; jx < 75; jx++)
                {
                    if (jx + 1 < 75)
                    {
                        elements[j][jx] = elements[j][jx + 1];
                    }
                }

                base_count[j]--;

                break;
            }
        }

        base_range[j] = 0;
        for (int ix = 0; ix < base_count[j]; ix++)
        {
            base_range[j] = max(base_range[j], dist[elements[j][ix]][j]);
        }
    };

    // optimisation
    int times = 5;
    while (times--)
    {
        for (int i = 0; i < NUM_TERMINAL; i++)
        {
            // undo its placement
            undo(i, terminal_to_base[i]);
            terminal_to_base[i] = -1;

            // find best option for it
            int base = 0;
            int min_dis = 1e9;

            for (int j = 0; j < NUM_BASE; j++)
            {
                int dist_ = dist[i][j];

                if (dist_ - base_range[j] < min_dis and base_count[j] < BASE_CAPACITY)
                {
                    min_dis = dist_ - base_range[j];
                    base = j;
                }
            }

            elements[base][base_count[base]] = i;
            base_count[base]++;
            base_range[base] = max(base_range[base], dist[i][base]);
            terminal_to_base[i] = base;
        }
    }
    // Answer back
    for (int i = 0; i < NUM_BASE; i++)
    {
        Base_range[i] = base_range[i];
    }

    for (int i = 0; i < NUM_TERMINAL; i++)
    {
        Terminal_to_base[i] = terminal_to_base[i];
        // cout << terminal_to_base[i] << " ";
    }
    // cout << endl;
}

//----------------------------------------------------------------------------------------------------------------

void solve(int Terminal_y[], int Terminal_x[], int Base_range[], int Terminal_to_base[])
{
    solve2(Terminal_y, Terminal_x, Base_range, Terminal_to_base);
}