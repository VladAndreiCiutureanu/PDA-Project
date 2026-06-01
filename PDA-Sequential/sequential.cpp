#include <iostream>
#include <fstream>
#include <map>
#include <algorithm>
#include <iomanip>
#include <chrono>
using namespace std;
using namespace std::chrono;

ifstream fin("../Inputs/input10.txt");
ofstream fout("Outputs/output10.txt");

int main()
{
	if (!fin.is_open()) {
		cerr << "Error: Could not open input file. Make sure 'Inputs/input1.txt' exists." << endl;
		return 1;
	}
	if (!fout.is_open()) {
		cerr << "Error: Could not open output file. Make sure the 'Outputs' directory exists." << endl;
		return 1;
	}

	cout << "Successfully opened files. Processing data..." << endl;

	auto start_time = high_resolution_clock::now();
	map<string, int> frequency;
	string word;
	while (fin >> word) {
		word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) {
			return ispunct(c);
			}), word.end());

		transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {
			return tolower(c);
			});

		if (word.empty()) {
			continue;
		}

		frequency[word]++;
	}

	fout << left << setw(20) << "Word" << "Count" << "\n";
	fout << "------------------------------\n";


	for (auto& word : frequency) {
		fout << left << setw(20) << word.first << word.second << "\n";
	}

	auto stop_time = high_resolution_clock::now();

	auto duration = duration_cast<milliseconds>(stop_time - start_time);

	fout << "------------------------------\n";
	fout << "Execution time: " << duration.count() << " milliseconds\n";

	return 0;
}