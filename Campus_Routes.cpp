//-------------------------------------------------------------------------------------------------
//This projects goal is to use a given file with different weights for paths around FGCU's campus
//and find the shortest path between two locations using Dijkstra's algorithm.

//the group working on this project are: Aiden Scalf, Abigail Morris, Cooper Smith, and William Wadsworth

//notation for the running time is V or 80 vertices and E for number of directed edges which is 288


#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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


//Main function to build the data structures from R1 to R4 and print a quick check

int main() {
	//R1 load the CSV file, and exit safely if the file wasn't found instead of crashing
	vector<row> rows = loadCSV("fgcu_campus.csv");
	if (rows.empty()) {
		cout << "Could not load fgcu_campus.csv (is it in the working directory?)\n";
		return 1;
	}

	//R2 collect every name from both the from and to fields, sort them, then remove duplicates
	//V[i] is the name of vertex i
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

	//sanity check, should print rows: 288 V: 80 Edges (directed): 288
	int E = 0;
	for (auto& l : adj) E += l.size();
	cout << "rows: " << rows.size() << " V: " << V.size() << " Edges (directed): " << E << "\n";

	//print the neighbors of one building, and test that an unknown name returns -1
	int h = lookup(V, "Holmes Hall");
	cout << "Holmes hall = index " << h << ", neighbors: \n";
	for (const edge& e : adj[h])
		cout << " " << e.heading << " " << e.dist << " m -> " << V[e.to] << "\n";
	cout << "lookup(\"Nowhere Hall\") = " << lookup(V, "Nowhere Hall") << "\n";
}