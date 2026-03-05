#include <iostream>
#include <map>
using namespace std;

extern void getInfo(int id, int &y, int &x);
extern void getRSSI(int i1, int i2, int &dy, int &dx);

int ABS(int x)
{
	return x < 0 ? -x : x;
}

int min(int x, int y)
{
	return x < y ? x : y;
}

static const int DEVICE_NUM = 10'000;
int mark[DEVICE_NUM];

// -----------------------------------------------------------------------------------------------

struct Device
{
	int y;
	int x;
	int chunck_x;
	int chunck_y;
	int size_x;
	int size_y;
	int order;
	int ix;

	Device()
	{
		y = -1e9;
		x = -1e9;
		order = -1;
		chunck_x = -1;
		chunck_y = -1;
		ix = -1;
	}

	Device(int _y, int _x)
	{
		x = _x;
		y = _y;
	}

	bool operator<(const Device b)
	{
		if (mark[ix] == 1)
			return true;
		if (mark[b.ix] == 1)
			return false;

		if (order != b.order)
			return order < b.order;

		int l_x = x - (x % size_x), r_x = l_x + size_x;
		int l_y = y - (y % size_y), r_y = l_y + size_y;

		// distance from boundary

		int dist_a = max(
			max(ABS(x - l_x), ABS(r_x - x)),
			max(ABS(y - l_y), ABS(r_y - y)));

		int dist_b = max(
			max(ABS(b.x - l_x), ABS(r_x - b.x)),
			max(ABS(b.y - l_y), ABS(r_y - b.y)));

		return dist_a < dist_b;

		if (x != b.x)
		{
			return x < b.x;
		}
		else
		{
			return y > b.y;
		}

		// try
		if (x != b.x)
		{
			if (chunck_x % 2 == 0)
				return x < b.x;
			else
				return x > b.x;
		}
		else
		{
			return y < b.y;
		}
	}
};

struct Distance
{
	int dy, dx;

	Distance()
	{
		dy = -1;
		dx = -1;
	}

	Distance(int _y, int _x)
	{
		dy = _y;
		dx = _x;
	}
};

struct Opt
{
	int id1;
	int id2;
	int dis;

	bool operator<=(Opt Temp)
	{
		return dis <= Temp.dis;
	}

	bool operator>(Opt Temp)
	{
		return dis > Temp.dis;
	}
};

static const int MAP_SIZE = 1'000'000;

static int paired = 0;
static int lastPaired = 0;

static long long SCORE = 0;
static bool ERROR = false;
static Device devices[DEVICE_NUM];
static Distance from_1[DEVICE_NUM];
static Distance from_2[DEVICE_NUM];
static int rev_arr[DEVICE_NUM];
static int Score = 0;
static int points = 0;

static int point1 = 0;
static int point2 = -1;

const int LM = 100;
Opt Vec[DEVICE_NUM * (2 * LM + 5)];
int sz_vec;

void swap_device(int i, int j)
{
	Device temp = devices[i];
	devices[i] = devices[j];
	devices[j] = temp;
}

int dist(int i, int j)
{
	return ABS(devices[i].x - devices[j].x) + ABS(devices[i].y - devices[j].y);
}

//------------------------------------------------------------------------------------------------

void getDist1(int ix)
{
	if (from_1[ix].dx == -1)
	{
		getRSSI(point1, ix, from_1[ix].dy, from_1[ix].dx);
		Score += 1000;
	}
}

void getDist2(int ix)
{
	if (from_2[ix].dx == -1)
	{
		getRSSI(point2, ix, from_2[ix].dy, from_2[ix].dx);
		Score += 1000;
	}
}

//------------------------------------------------------------------------------------------------
// FIND POINTS

void setPoints()
{

	point1 = 0;

	point2 = 1;

	while (point2 < DEVICE_NUM)
	{
		getDist1(point2);
		if (from_1[point2].dx && from_1[point2].dy)
		{
			break;
		}
		point2++;
	}

	devices[point1].ix = 0;
	devices[point2].ix = point2;

	devices[point1].y = 0;
	devices[point1].x = 0;

	devices[point2].y = from_1[point2].dy;
	devices[point2].x = from_1[point2].dx;
}

void find_all_points()
{

	int min_x = 0;
	int min_y = 0;

	for (int i = 1; i < DEVICE_NUM; ++i)
	{

		devices[i].ix = i;

		if (i == point2)
			continue;

		int dx1, dy1;
		getRSSI(0, i, dy1, dx1);
		Score += 1000;

		int dx2, dy2;
		getRSSI(point2, i, dy2, dx2);
		Score += 1000;

		int tot_x = dx1 + dx2;
		int tot_y = dy1 + dy2;

		int co_x, co_y;

		// Identifying X Coordinate

		if (tot_x > devices[point2].x)
		{

			if (dx1 < dx2)
				co_x = devices[point1].x - dx1;
			else
				co_x = devices[point1].x + dx1;
		}
		else
		{
			co_x = devices[point1].x + dx1;
		}

		min_x = min(min_x, co_x);

		// Identifying Y Coordinate

		if (tot_y > devices[point2].y)
		{

			if (dy1 < dy2)
				co_y = devices[point1].y - dy1;
			else
				co_y = devices[point1].y + dy1;
		}
		else
		{
			co_y = devices[point1].y + dy1;
		}

		min_y = min(min_y, co_y);

		devices[i].x = co_x;
		devices[i].y = co_y;
	}

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		devices[i].x -= min_x;
		devices[i].y -= min_y;
	}
}

//------------------------------------------------------------------------------------------------
// SORT DEVICES

int partition(int low, int high)
{

	Device pivot = devices[high];

	int i = low - 1;

	for (int j = low; j <= high - 1; j++)
	{
		if (devices[j] < pivot)
		{
			i++;
			swap_device(i, j);
		}
	}

	swap_device(i + 1, high);
	return i + 1;
}

void sort_array(int low, int high)
{

	if (low < high)
	{

		int pi = partition(low, high);

		sort_array(low, pi - 1);
		sort_array(pi + 1, high);
	}
}

//------------------------------------------------------------------------------------------------
// HANDLE CHUNCK

void order_array(int size_x, int size_y)
{

	int num_blocks_x = 1'000'000 / size_x + 1;
	int num_blocks_y = 1'000'000 / size_y + 1;

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		devices[i].chunck_x = devices[i].x / size_x;
		devices[i].chunck_y = devices[i].y / size_y;

		devices[i].size_x = size_x;
		devices[i].size_y = size_y;

		// snake order
		// if (devices[i].chunck_x % 2 == 0)
		{
			// left-to-right
			devices[i].order = devices[i].chunck_x * num_blocks_y + devices[i].chunck_y;
		}
		// else
		// {
		// 	// right-to-left
		// 	devices[i].order = devices[i].chunck_x * num_blocks_y + (num_blocks_y - 1 - devices[i].chunck_y);
		// }
	}

	sort_array(0, DEVICE_NUM - 1);
}

void Sort_Vec(int first, int last)
{
	int pivot;
	int i;
	int j;
	Opt temp;

	if (first < last)
	{
		pivot = first;
		i = first;
		j = last;

		while (i < j)
		{
			while (Vec[i] <= Vec[pivot] && i < last)
			{
				i++;
			}
			while (Vec[j] > Vec[pivot])
			{
				j--;
			}
			if (i < j)
			{
				temp = Vec[i];
				Vec[i] = Vec[j];
				Vec[j] = temp;
			}
		}

		temp = Vec[pivot];
		Vec[pivot] = Vec[j];
		Vec[j] = temp;

		Sort_Vec(first, j - 1);
		Sort_Vec(j + 1, last);
	}
}

void Process(int i, int j, int pair[])
{

	if (j - i + 1 == 1)
	{
		return;
	}
	// cout << "Processing " << i << ' ' << j << endl;
	sz_vec = 0;

	for (int k = i; k < j; ++k)
	{
		if (mark[devices[k].ix])
			continue;
		for (int l = k + 1; l < j; ++l)
		{
			if (mark[devices[l].ix])
				continue;

			int dis = ABS(devices[k].x - devices[l].x) + ABS(devices[k].y - devices[l].y);

			Vec[sz_vec++] = {devices[k].ix, devices[l].ix, dis};
		}
	}

	Sort_Vec(0, sz_vec - 1);

	for (int i = 0; i < sz_vec; ++i)
	{

		int id1 = Vec[i].id1, id2 = Vec[i].id2;
		Score += Vec[i].dis;

		if (mark[id1] or mark[id2])
			continue;

		points += 2;
		pair[id1] = id2;
		pair[id2] = id1;

		mark[id1] = 1;
		mark[id2] = 1;

		paired++;
	}
}

static int updated[10'000];
static int pair_list[10'0][5];
int ls = 0;

#include <set>
#include <vector>

int Process_optimisations(int pair[])
{
	set<vector<int>> st;

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		for (int j = 0; j < DEVICE_NUM; j++)
		{
			if (pair[i] < i or pair[j] < j or pair[i] == j)
				continue;
			int i1 = i, i2 = pair[i], j1 = j, j2 = pair[j];

			int curr = dist(rev_arr[i1], rev_arr[i2]) + dist(rev_arr[j1], rev_arr[j2]);

			int alternate = max(
				dist(rev_arr[i1], rev_arr[j1]) + dist(rev_arr[i2], rev_arr[j2]),
				dist(rev_arr[i2], rev_arr[j1]) + dist(rev_arr[i1], rev_arr[j2]));

			if (alternate < curr)
			{
				st.insert({curr - alternate, i1, i2, j1, j2});
			}

			if (st.size() > 100000)
				st.erase(st.begin());
		}
	}

	map<int, int> mp;

	int sum = 0;

	while (st.size())
	{
		vector<int> v = *--st.end();

		st.erase(v);

		if (mp[v[1]]==1 or mp[v[2]]==1 or mp[v[3]]==1 or mp[v[4]]==1)
			continue;

		int i1 = v[1], i2 = v[2], j1 = v[3], j2 = v[4];

		int alternate1 = dist(rev_arr[i1], rev_arr[j1]) + dist(rev_arr[i2], rev_arr[j2]);
		int alternate2 = dist(rev_arr[i2], rev_arr[j1]) + dist(rev_arr[i1], rev_arr[j2]);

		sum += v[0];

		if (alternate1 < alternate2)
		{
			pair[i1] = j1;
			pair[i2] = j2;
			pair[j1] = i1;
			pair[j2] = i2;
		}
		else
		{
			pair[i1] = j2;
			pair[i2] = j1;
			pair[j1] = i2;
			pair[j2] = i1;
		}

		mp[i1] = 1;
		mp[i2] = 1;
		mp[j1] = 1;
		mp[j1] = 1;
	}

	return sum;
}

//------------------------------------------------------------------------------------------------
// for big chuncks

// Maximum chunk size we can handle with bitmask DP
const int MAX_CHUNK = 20;

int bitmask_dp[1 << MAX_CHUNK];		// minimal total distance for each mask
int bitmask_choice[1 << MAX_CHUNK]; // stores which pair we chose for this mask

int getDist(const Device &a, const Device &b)
{
	return ABS(a.x - b.x) + ABS(a.y - b.y);
}

void OptimalPairChunk(int start, int end, int pair[])
{
	int n = end - start;
	if (n <= 1)
		return; // nothing to pair

	if (n > MAX_CHUNK)
	{ // fallback to greedy for larger chunks
		for (int i = start; i < end; i++)
		{
			if (mark[devices[i].ix])
				continue;
			int best_j = -1;
			int best_dist = 1e9;
			for (int j = i + 1; j < end; j++)
			{
				if (mark[devices[j].ix])
					continue;
				int d = getDist(devices[i], devices[j]);
				if (d < best_dist)
				{
					best_dist = d;
					best_j = j;
				}
			}
			if (best_j != -1)
			{
				pair[devices[i].ix] = devices[best_j].ix;
				pair[devices[best_j].ix] = devices[i].ix;
				mark[devices[i].ix] = mark[devices[best_j].ix] = 1;
				paired++;
			}
		}
		return;
	}

	int full_mask = (1 << n) - 1;
	for (int mask = 0; mask <= full_mask; mask++)
	{
		bitmask_dp[mask] = 1e9;
		bitmask_choice[mask] = -1;
	}
	bitmask_dp[0] = 0;

	for (int mask = 0; mask <= full_mask; mask++)
	{
		int first = -1;
		for (int k = 0; k < n; k++)
		{
			if (!(mask & (1 << k)))
			{
				first = k;
				break;
			}
		}
		if (first == -1)
			continue;

		for (int second = first + 1; second < n; second++)
		{
			if (!(mask & (1 << second)))
			{
				int new_mask = mask | (1 << first) | (1 << second);
				int new_dist = bitmask_dp[mask] + getDist(devices[start + first], devices[start + second]);
				if (new_dist < bitmask_dp[new_mask])
				{
					bitmask_dp[new_mask] = new_dist;
					bitmask_choice[new_mask] = first * MAX_CHUNK + second;
				}
			}
		}
	}

	int mask = full_mask;
	while (mask)
	{
		int val = bitmask_choice[mask];
		if (val == -1)
			break; // safety check, shouldn't happen for valid DP
		int first = val / MAX_CHUNK;
		int second = val % MAX_CHUNK;
		pair[devices[start + first].ix] = devices[start + second].ix;
		pair[devices[start + second].ix] = devices[start + first].ix;
		mark[devices[start + first].ix] = 1;
		mark[devices[start + second].ix] = 1;
		mask ^= (1 << first);
		mask ^= (1 << second);
	}
}

//------------------------------------------------------------------------------------------------

void init()
{

	Score = 0;
	points = 0;

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		devices[i] = Device();
		from_1[i] = Distance();
		from_2[i] = Distance();
	}

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		mark[i] = 0;
	}

	paired = 0;
	lastPaired = 0;
}

static int orders[6][2] = {
	{4999, 4999},
	{6000, 6000},
	{7000, 7000},
	{8000, 8000},
	{9000, 9000},
	{10000, 10000},
};

static long long dist_arr[10] = {1000, 3000, 5000, 6000, 7000, 8000, 9000, 10000, 150000, 2'000'000'000'000};
int o_s = 6;

void test(int pair[])
{

	init();

	// find point coordinates
	setPoints();
	find_all_points();

	// cout << "Score for points finding : " << Score << " - " << points << endl;

	
	points = 0;
	Score = 0;
	
	order_array(4999, 4999);
	
	for (int i = 0; i < DEVICE_NUM; i++)
		rev_arr[devices[i].ix] = i;
	
	for (int i = 0; i < DEVICE_NUM; i++)
	{
		int j = i + 1;
		while (j < DEVICE_NUM and devices[j].order == devices[i].order)
			j++;

		Process(i, j, pair);
		i = j - 1;
	}

	// cout << "Score for chunck pairing : " << Score << " - " << points << endl;

	// cout << paired * 2 << endl;
	// cout << 10'000 - paired * 2 << endl;
	// cout << "Pairing after group based pairing : " << paired - lastPaired << endl;
	// lastPaired = paired;

	// points = 0;
	// Score = 0;

	// order_array(1,1);

	// for (int i = 0; i < DEVICE_NUM; i++)
	// {
	// 	int j = i + 1;
	// 	while (j < DEVICE_NUM and devices[j].order == devices[i].order)
	// 		j++;

	// 	Process(i, j, pair);
	// 	i = j - 1;
	// }

	// cout << "Score for chunk pairing2 : " << Score << " - " << points << endl;

	points = 0;
	Score = 0;

	for (int i = 0; i < DEVICE_NUM; i++)
	{
		if (mark[devices[i].ix])
			continue;
		int min_ix = -1;
		long long mini = 1e9;

		for (int j = i + 1; j < DEVICE_NUM; j++)
		{
			int dis = ABS(devices[i].x - devices[j].x) + ABS(devices[i].y - devices[j].y);
			if (mark[devices[j].ix] == 0 and dis < mini)
			{
				mini = dis;
				min_ix = j;
			}
		}
		if (min_ix != -1)
		{
			pair[devices[i].ix] = devices[min_ix].ix;
			pair[devices[min_ix].ix] = devices[i].ix;
			mark[devices[min_ix].ix] = 1;
			mark[devices[i].ix] = 1;
			paired++;
			points += 2;
			Score += ABS(devices[i].x - devices[min_ix].x) + ABS(devices[i].y - devices[min_ix].y);
		}
	}

	// cout << "Score for __rest finding : " << Score << " - " << points << endl;

	int opt = Process_optimisations(pair);

	// cout << opt << endl;

	// cout << "paired after " << dist_arr[d] << " distance :" << paired-lastPaired << endl;
	// lastPaired = paired;

	// cout << paired << endl;

	int count = 0;

	int count_left = 0;
	for (int i = 0; i < DEVICE_NUM; i++)
	{
		if (pair[i] < 0 or pair[i] > 10000 or pair[i] == i)
		{
			count_left++;
		}
	}

	// cout << count_left << endl;
	// cout << count_left << endl;
	// for (auto x : mp)
	// {
	// 	cout << x.first << " " << x.second << endl;
	// }

	// cout << count << endl;

	// return;

	// int cnt = 0;

	// for (int i = 0; i < DEVICE_NUM; i++) {
	// 	if (pair[i]<0 or pair[i]>DEVICE_NUM) {
	// 		cnt++;
	// 	}
	// }
	// cout << cnt << endl;
}

/*
res-> brute force = 759'890'789
*/
