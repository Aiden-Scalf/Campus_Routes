//-------------------------------------------------------------------------------------------------
//This projects goal is to use a given file with different weights for paths around FGCU's campus
//and find the shortest path between two locations using Dijkstra's algorithm.

//the group working on this project are: Aiden Scalf, Abigail Morris, Cooper Smith, and William Wadsworth

//notation for the running time is V or 80 vertices and E for number of directed edges which is 288


#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

//One line of the CSV file is represented by this struct. The fields are the two locations, the heading, the distance in meters, and the speed limit in meters per second.

struct row {
	string from, to, heading; //the building names and the direction(N,S,E,W,NE,..etc.)
	double dist, speed;       //distance in meters and speend in meters per sec
};


//One entry in the adjacency list. The "from" building and the "to" building are represented by their index in the vector of unique building names.
struct edge {
	int to;
	string heading;
	double dist, speed;       //time to walk this edge is dist over speed
};

// R1: load the given CSV file 


//splits one CSV line into fields, taking care of quoted commas
//returns a vector of strings, one for each field
//running time is O(L) where L is the length of a line 

vector<string> splitline(const string& line) {
	vector<string> f;
	string cur;
	bool inQ = false;
	for (char c : line) {
		if (c == '"')  inQ = !inQ;
		else if (c == ',' && !inQ) {
			f.push_back(cur);
			cur.clear();               //the end of a field, so we push the current field into the vector and clear it for the next field
		}

		else if (c != '\r') cur += c;     //skip windoes carriage returns 
	}
	f.push_back(cur);                   // the last field doesnt have a comma after it
	return f;
}

//reads the CSV file and returns one row per line
//lines that dont have 5 fields are ignored
//Running time is O(N) where N is the number of lines or 288

vector<row> loadCSV(const string& path) {
	vector<row> rows;
	ifstream in(path);
	string line;
	while (getline(in, line)) {
		if (line.empty()) continue;
		vector<string> f = splitline(line);
		if (f.size() != 5) continue;
		rows.push_back({ f[0], f[1], f[2], stod(f[3]), stod(f[4]) }); //stod = string to double
	}
	return rows;
}

// R2 the vertex list (sort and then remove duplicates)
//

//mergesort on the range of a[lo..hi). splits in hald and sorts each half recursivly
//then merge the two sorted halves by repeatedly taking the smaller of the two front elements
// the running time is O(n log n) where n is the names. Here n is equal to 567 
//because every name repeats in both the from and to columns in the CSV file

void mergesort(vector<string>& a, int lo, int hi) {
	if (hi - lo < 2) return;     // 0 or 1 elements are already sorted
	int mid = (lo + hi) / 2;
	mergesort(a, lo, mid);
	mergesort(a, mid, hi);
	vector<string> tmp;         //merge sort into a temporary array
	int i = lo, j = mid;
	while (i < mid && j < hi) tmp.push_back(a[j] < a[i] ? a[j++] : a[i++]);
	while (i < mid) tmp.push_back(a[i++]);    //left half 
	while (j < hi) tmp.push_back(a[j++]);     //right half 
	for (int k = 0; k < (int)tmp.size(); k++) a[lo + k] = tmp[k];  //copy back 
}

//removes duplicares from a sorted list. tjis only works after sorting because the equal names end
//up being next to eachother, so we only need to compare each name to the last one that was kept
//The running time is O(n), because of a single pass

vector<string> dedupesorted(const vector<string>& a) {
	vector<string> out;
	for (const string& s : a) if (out.empty() || out.back() != s)
		out.push_back(s);
	return out;
}

// R3 lookup the building name --> index


//binary search on the sorted vertex list. check the middle name, then throw away the half
//that cant contain the target. Return -1 if the name isnt found in the list
//The running time is O (log V). this is why we sorted a plain scan woild be O(V) per lookup


int lookup(const vector<string>& V, const string& name) {
	int lo = 0, hi = (int)V.size() - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (V[mid] == name) return mid;
		if (V[mid] < name) lo = mid + 1; //target is in the right half
		else hi = mid - 1;               //target is in the left half
	}
	return -1;
}


// R5 shortest / fastest route: Dijkstra with a hand-written binary min-heap
//

//binary min-heap of vertex indices keyed by d[]. pos[v] tracks where v sits in the heap so
//DECREASE-KEY can find it in O(1) and then sift it up in O(log V)
struct MinHeap {
	vector<int> h;          //heap array of vertex indices
	vector<int> pos;        //pos[v] = index of v in h, or -1 if not in the heap
	const vector<double>* key;

	MinHeap(int n, const vector<double>* k) : pos(n, -1), key(k) {}
	bool empty() const { return h.empty(); }
	bool less(int a, int b) const { return (*key)[h[a]] < (*key)[h[b]]; }
	void swapAt(int a, int b) { swap(h[a], h[b]); pos[h[a]] = a; pos[h[b]] = b; }

	void siftUp(int i) {                       //O(log V)
		while (i > 0 && less(i, (i - 1) / 2)) { swapAt(i, (i - 1) / 2); i = (i - 1) / 2; }
	}
	void siftDown(int i) {                     //O(log V)
		int n = (int)h.size();
		while (true) {
			int l = 2 * i + 1, r = l + 1, m = i;
			if (l < n && less(l, m)) m = l;
			if (r < n && less(r, m)) m = r;
			if (m == i) return;
			swapAt(i, m); i = m;
		}
	}
	void insert(int v) { h.push_back(v); pos[v] = (int)h.size() - 1; siftUp(pos[v]); }   //O(log V)
	int extractMin() {                         //O(log V): take the root, move last to root, sift down
		int v = h[0];
		swapAt(0, (int)h.size() - 1);
		h.pop_back(); pos[v] = -1;
		if (!h.empty()) siftDown(0);
		return v;
	}
	void decreaseKey(int v) { siftUp(pos[v]); } //caller already lowered key[v]; O(log V)
	bool contains(int v) const { return pos[v] != -1; }
};

//weight functions: shortest uses distance, fastest uses time = distance / speed
double weightOf(const edge& e, bool fastest) { return fastest ? e.dist / e.speed : e.dist; }

//Dijkstra from source s. fills d[] (best known cost) and pi[] (predecessor on the best path)
//every vertex is inserted once and extracted once, every edge is relaxed once:
//O((V + E) log V) with the binary heap. traceSteps > 0 prints the first few EXTRACT-MIN steps
void dijkstra(const vector<vector<edge>>& adj, const vector<string>& V, int s, bool fastest,
	vector<double>& d, vector<int>& pi, int traceSteps = 0) {
	int n = (int)adj.size();
	d.assign(n, INFINITY);
	pi.assign(n, -1);
	d[s] = 0;
	MinHeap Q(n, &d);
	for (int v = 0; v < n; v++) Q.insert(v);   //INITIALIZE-SINGLE-SOURCE, Q = all vertices
	int step = 0;
	while (!Q.empty()) {
		int u = Q.extractMin();
		if (d[u] == INFINITY) break;            //remaining vertices are unreachable
		if (step < traceSteps) {
			cout << "  EXTRACT-MIN #" << step + 1 << ": " << V[u] << " (d = " << fixed << setprecision(2) << d[u] << ")\n"; cout.unsetf(ios::fixed);
		}
		for (const edge& e : adj[u]) {          //RELAX(u, v, w)
			double nd = d[u] + weightOf(e, fastest);
			if (Q.contains(e.to) && nd < d[e.to]) {
				if (step < traceSteps)
					{ cout << "      relax " << V[e.to] << ": ";
					if (d[e.to] == INFINITY) cout << "inf"; else cout << fixed << setprecision(2) << d[e.to];
					cout << " -> " << fixed << setprecision(2) << nd << "\n"; cout.unsetf(ios::fixed); }
				d[e.to] = nd; pi[e.to] = u; Q.decreaseKey(e.to);
			}
		}
		step++;
	}
}

//R6 path reconstruction: walk pi[] back from t to s, then reverse. O(V)
vector<int> buildPath(const vector<int>& pi, int s, int t) {
	vector<int> rev;
	for (int v = t; v != -1; v = pi[v]) { rev.push_back(v); if (v == s) break; }
	if (rev.back() != s) return {};             //t not reachable
	vector<int> path;
	for (int i = (int)rev.size() - 1; i >= 0; i--) path.push_back(rev[i]);
	return path;
}

//finds the edge u -> v in the adjacency list (used to print heading and distance of each leg)
const edge* findEdge(const vector<vector<edge>>& adj, int u, int v) {
	for (const edge& e : adj[u]) if (e.to == v) return &e;
	return nullptr;
}

//R6 route output: one line per leg, then total distance and total time
void printRoute(const vector<vector<edge>>& adj, const vector<string>& V, int s, int t, bool fastest, int trace = 0) {
	vector<double> d; vector<int> pi;
	dijkstra(adj, V, s, fastest, d, pi, trace);
	vector<int> path = buildPath(pi, s, t);
	cout << (fastest ? "Fastest" : "Shortest") << " route, " << V[s] << " to " << V[t] << ":\n";
	if (path.empty()) { cout << "  no route\n"; return; }
	double totalDist = 0, totalTime = 0;
	for (int i = 0; i + 1 < (int)path.size(); i++) {
		const edge* e = findEdge(adj, path[i], path[i + 1]);
		cout << "  " << left << setw(28) << V[path[i]] << setw(3) << e->heading << " "
			<< right << setw(7) << fixed << setprecision(2) << e->dist << " m -> " << V[path[i + 1]] << "\n";
		totalDist += e->dist; totalTime += e->dist / e->speed;
	}
	int secs = (int)lround(totalTime);
	cout << "Total distance: " << fixed << setprecision(2) << totalDist << " m\n";
	cout << "Total time: " << setprecision(1) << totalTime << " s (" << secs / 60 << " min " << secs % 60 << " s)\n\n";
	cout.unsetf(ios::fixed); cout << setprecision(6);
}

//prompts until the user types a name that is in the vertex list (R5: unknown name -> message + new prompt)
int promptName(const vector<string>& V, const string& label) {
	while (true) {
		cout << label;
		string s;
		if (!getline(cin, s)) exit(0);
		int i = lookup(V, s);
		if (i != -1) return i;
		cout << "  Unknown location \"" << s << "\". Try again.\n";
	}
}
//R7 travelling salesman tour: brute force (optimal) vs nearest neighbor

//removes leading and trailing spaces from a string
string trim(const string& s) {
	size_t a = s.find_first_not_of(" \t\r\n");
	if (a == string::npos) return "";
	size_t b = s.find_last_not_of(" \t\r\n");
	return s.substr(a, b - a + 1);
}

//tries every order of the k stops. Index 0 of D is the start, 1..k are the stops.
//perm holds the stops chosen so far, cost is the distance so far (start -> ... -> last).
//When all k stops are placed, add the leg back to the start and keep the order if it is the best.
//Running time is O(k! * k) in total, because there are k! complete orders
void permute(const vector<vector<double>>& D, int k, vector<int>& perm, vector<bool>& used,
	double cost, double& best, vector<int>& bestPerm, long long& count) {
	int last = perm.empty() ? 0 : perm.back();
	if ((int)perm.size() == k) {
		double total = cost + D[last][0];     //return trip to the start
		count++;
		if (total < best) { best = total; bestPerm = perm; }
		return;
	}
	for (int i = 1; i <= k; i++) {
		if (used[i]) continue;
		used[i] = true; perm.push_back(i);
		permute(D, k, perm, used, cost + D[last][i], best, bestPerm, count);
		perm.pop_back(); used[i] = false;
	}
}

//prints "Start, stop, stop, ..., Start" for an order of stop indices (names[0] is the start)
void printTourOrder(const vector<string>& names, const vector<int>& order) {
	cout << names[0];
	for (int i : order) cout << ", " << names[i];
	cout << ", " << names[0] << "\n";
}

//asks for a start and a list of stops, then prints the brute force and nearest neighbor tours.
//Dijkstra is run once from each of the k+1 locations to fill the distance matrix: O(k (V + E) log V)
void runTour(const vector<vector<edge>>& adj, const vector<string>& V) {
	int s = promptName(V, "Start: ");

	//read a comma separated list of stops, re-prompting if any name is unknown
	vector<int> nodes = { s };
	while (true) {
		cout << "Stops (comma separated): ";
		string line;
		if (!getline(cin, line)) exit(0);
		vector<int> stops;
		bool ok = true;
		for (const string& part : splitline(line)) {
			string name = trim(part);
			if (name.empty()) continue;
			int i = lookup(V, name);
			if (i == -1) { cout << "  Unknown location \"" << name << "\". Try again.\n"; ok = false; break; }
			bool dup = (i == s);
			for (int x : stops) if (x == i) dup = true;
			if (!dup) stops.push_back(i);       //ignore repeats and the start itself
		}
		if (!ok) continue;
		if (stops.empty()) { cout << "  Enter at least one stop.\n"; continue; }
		if (stops.size() > 10) { cout << "  Brute force is limited to 10 stops.\n"; continue; }
		nodes.insert(nodes.end(), stops.begin(), stops.end());
		break;
	}
	int k = (int)nodes.size() - 1;

	//D[i][j] = shortest walking distance between tour location i and j
	vector<vector<double>> D(k + 1, vector<double>(k + 1, 0));
	for (int i = 0; i <= k; i++) {
		vector<double> d; vector<int> pi;
		dijkstra(adj, V, nodes[i], false, d, pi);
		for (int j = 0; j <= k; j++) {
			D[i][j] = d[nodes[j]];
			if (D[i][j] == INFINITY) { cout << "  No route between " << V[nodes[i]] << " and " << V[nodes[j]] << ".\n"; return; }
		}
	}

	vector<string> names;
	for (int v : nodes) names.push_back(V[v]);

	//brute force
	vector<int> perm, bestPerm;
	vector<bool> used(k + 1, false);
	double best = INFINITY;
	long long count = 0;
	permute(D, k, perm, used, 0, best, bestPerm, count);

	//nearest neighbor: always walk to the closest unvisited stop, then go home
	vector<int> order;
	vector<bool> seen(k + 1, false);
	int cur = 0;
	double nnTotal = 0;
	for (int step = 0; step < k; step++) {
		int nxt = -1;
		for (int i = 1; i <= k; i++)
			if (!seen[i] && (nxt == -1 || D[cur][i] < D[cur][nxt])) nxt = i;
		seen[nxt] = true; order.push_back(nxt);
		nnTotal += D[cur][nxt]; cur = nxt;
	}
	nnTotal += D[cur][0];

	//output
	cout << "\nTour from " << names[0] << ": ";
	for (int i = 1; i <= k; i++) cout << names[i] << (i < k ? ", " : "\n");
	cout << "Optimal: "; printTourOrder(names, bestPerm);
	cout << fixed << setprecision(2);
	cout << "total " << best << " m (brute force: " << count << " orders)\n";
	cout << "Nearest neighbor: "; printTourOrder(names, order);
	cout << "total " << nnTotal << " m\n";
	cout << setprecision(3) << "Ratio: " << nnTotal / best << "\n\n";
	cout.unsetf(ios::fixed); cout << setprecision(6);
}

//Main function: build the data structures (R1 to R4), then answer route queries (R5, R6)

int main(int argc, char** argv) {
	//R1 load the CSV file, and exit safely if the file wasn't found instead of crashing
	vector<row> rows = loadCSV("data/fgcu_campus.csv");
	if (rows.empty()) {
		cout << "Could not load fgcu_campus.csv (is it in the working directory?)\n";
		return 1;
	}

	//R2 collect every name from both the from and to fields, sort them, then remove duplicates
	vector<string> names;
	for (const row& r : rows) {
		names.push_back(r.from);
		names.push_back(r.to);
	}
	mergesort(names, 0, (int)names.size());
	vector<string> V = dedupesorted(names);

	//R4 adjacency list: adj[i] holds every edge leaving vertex i
	//uses O(V + E) space, while a matrix would need 80 x 80 = 6400 cells
	vector<vector<edge>> adj(V.size());
	for (const row& r : rows) {
		adj[lookup(V, r.from)].push_back({ lookup(V, r.to), r.heading, r.dist, r.speed });
	}
	int E = 0;
	for (auto& l : adj) E += (int)l.size();
	cout << "Loaded " << rows.size() << " rows, V = " << V.size() << ", E = " << E << "\n";

	bool trace = (argc > 1 && string(argv[1]) == "--trace");   //prints the first 3 EXTRACT-MIN steps

	while (true) {
		cout << "\n[r] route  [t] tour [l] list locations  [q] quit: ";
		string c;
		if (!getline(cin, c)) break;
		if (c == "q") break;
		if (c == "l") { for (int i = 0; i < (int)V.size(); i++) cout << "  " << i << " " << V[i] << "\n"; continue; }
		if (c == "r") {
			int s = promptName(V, "From: ");
			int t = promptName(V, "To: ");
			string mode;
			while (true) {
				cout << "shortest, fastest, or both [s/f/b]: ";
				if (!getline(cin, mode)) return 0;
				if (mode == "s" || mode == "f" || mode == "b") break;
			}
			cout << "\n";
			if (mode != "f") printRoute(adj, V, s, t, false, trace ? 3 : 0);
			if (mode != "s") printRoute(adj, V, s, t, true, trace ? 3 : 0);
		}
		if (c == "t") { runTour(adj, V); continue; }

	}
}
