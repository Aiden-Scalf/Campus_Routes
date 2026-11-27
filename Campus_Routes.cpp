//-------------------------------------------------------------------------------------------------
//This projects goal is to use a given file with different weights for paths around FGCU's campus
//and find the shortest path between two locations using Dijkstra's algorithm.

//the group working on this project are: Aiden Scalf, Abigail Morris, Cooper Smith, and William Wadsworth

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct row {
	string from, to, heading;
	double dist, speed;
};

struct edge {
	int to;
	string heading;
	double dist, speed;
};

// R1
//

vector<string> splitline(const string& line) {
	vector<string> f;
	string cur;
	bool inQ = false;
	for (char c : line) {
		if (c == '"')  inQ = !inQ;
		else if (c == ',' && !inQ) {
			f.push_back(cur);
			cur.clear();
		}

		else if (c != '\r') cur += c;
	}
	f.push_back(cur);
	return f;
}

vector<row> loadCSV(const string& path) {
	vector<row> rows;
	ifstream in(path);
	string line;
	while (getline(in, line)) {
		if (line.empty()) continue;
		vector<string> f = splitline(line);
		if (f.size() != 5) continue;
		rows.push_back({ f[0], f[1], f[2], stod(f[3]), stod(f[4]) });
	}
	return rows;
}

// R2
//

void mergesort(vector<string>& a, int lo, int hi) {
	if (hi - lo < 2) return;
	int mid = (lo + hi) / 2;
	mergesort(a, lo, mid);
	mergesort(a, mid, hi);
	vector<string> tmp;
	int i = lo, j = mid;
	while (i < mid && j < hi) tmp.push_back(a[j] < a[i] ? a[j++] : a[i++]);
	while (i < mid) tmp.push_back(a[i++]);
	while (j < hi) tmp.push_back(a[j++]);
	for (int k = 0; k < (int)tmp.size(); k++) a[lo + k] = tmp[k];
}

//
vector<string> dedupesorted(const vector<string>& a) {
	vector<string> out;
	for (const string& s : a) if (out.empty() || out.back() != s)
		out.push_back(s);
	return out;
}

// R3

int lookup(const vector<string>& V, const string& name) {
	int lo = 0, hi = (int)V.size() - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (V[mid] == name) return mid;
		if (V[mid] < name) lo = mid + 1;
		else hi = mid - 1;
	}
	return -1;
}

int main() {
	vector<row> rows = loadCSV("fgcu_campus.csv");

	vector<string> names;
	for (const row& r : rows) {
		names.push_back(r.from);
		names.push_back(r.to);
	}
	mergesort(names, 0, (int)names.size());
	vector<string> V = dedupesorted(names);

	vector<vector<edge>> adj(V.size());
	for (const row& r : rows) {
		adj[lookup(V, r.from)].push_back({ lookup(V, r.to), r.heading, r.dist, r.speed });
	}

	int E = 0;
	for (auto& l : adj) E += l.size();
	cout << "rows: " << rows.size() << " V: " << V.size() << " Edges (directed): " << E << "\n";
	int h = lookup(V, "Holmes Hall");
	cout << "Holmes hall = index " << h << ", neighbors: \n";
	for (const edge& e : adj[h])
		cout << " " << e.heading << " " << e.dist << " m -> " << V[e.to] << "\n";
	cout << "lookup(\"Nowhere Hall\") = " << lookup(V, "Nowhere Hall") << "\n";
}