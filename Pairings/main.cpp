#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;

auto st = high_resolution_clock::now();
auto ending = st + nanoseconds((int64_t)(10e9));


int rssi = 0;

static unsigned long long seed = 5;
static int pseudo_rand(void) {
	seed = seed * 25214903917ULL + 11ULL;
	return (seed >> 16) & 0x3fffffff;
}

class MyNumPunct : public numpunct<char> { // number split
    protected:
	virtual char   do_thousands_sep() const { return '\''; }
	virtual string do_grouping()      const { return "\3"; }
};
//======================Start of problem==========================
struct Device {
    int y;
	int x;
};

static const int DEVICE_NUM = 10'000;
static const int MAP_SIZE = 1'000'000;

static long long SCORE = 0;
static bool		 ERROR = false;
static Device	 devices[DEVICE_NUM];
static int	     pairs[DEVICE_NUM];

extern void test(int pairs[]);

void getInfo(int id, int &y, int &x) {
	if (ERROR) return;
	if (id < 0 || id >= DEVICE_NUM) {
        ERROR = true;
		return;
	}
	y = devices[id].y;
	x = devices[id].x;
	SCORE += 10'000'000;
}

void getRSSI(int i1, int i2, int &dy, int &dx) {
	if (ERROR) return;
	if (i1 < 0 || i1 >= DEVICE_NUM || i2 < 0 || i2 >= DEVICE_NUM) {
		ERROR = true;
		return;
	}
	SCORE += 1'000;
	dy = abs(devices[i1].y - devices[i2].y);
	dx = abs(devices[i1].x - devices[i2].x);
}

static bool run() {
	for (int i = 0; i < DEVICE_NUM; ++i) {
		devices[i].x = pseudo_rand() % MAP_SIZE;
		devices[i].y = pseudo_rand() % MAP_SIZE;
		pairs[i] = -1;
	}
	test(pairs);
	for (int i = 0; i < DEVICE_NUM; ++i) {
		int i2 = pairs[i];
		if (i2 == -1 || i2 == i || pairs[i2] != i) {
			ERROR = true;
			return false;
		}	
		if (i2 < i) continue;
		SCORE += abs(devices[i].y - devices[i2].y) + abs(devices[i].x - devices[i2].x);
	}
	return true;
}

int main(int argc, char *argv[]) {
	for (int tc = 0; tc < 10; ++tc) if (!run()) break;

	auto en = high_resolution_clock::now();
	double time = duration_cast<microseconds>(en - st).count();
	if (en > ending || SCORE >= 1'000'000'000LL) ERROR = true;

	cout.imbue(locale(locale::classic(), new MyNumPunct));
	cout << (ERROR ? "FAIL" : "PASS") << endl;
	cout << "Time:  " << time / 1e6 << endl;
	cout << "Score: " << SCORE << endl;

	ending += nanoseconds(SCORE * 10);
	this_thread::sleep_until(ending);
	return 0;
}
