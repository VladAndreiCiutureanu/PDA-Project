#include <iostream>
#include <fstream>
#include <map>
#include <omp.h>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <filesystem>

using namespace std;
using namespace std::chrono;
namespace fs = std::filesystem;

string clean_word(string word) {
	word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) {
		return ispunct(c);
		}), word.end());

	transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {return tolower(c); });

	return word;
}

streampos find_word_boundary(ifstream& f, streampos offset) {
	f.seekg(offset);
	char c;
	while (f.get(c)) {
		if (isspace((unsigned char)c)) { 
			return f.tellg();
		}
	}
	return f.tellg();
}

int main() {
	const string input_file = "../Inputs/input10.txt";
	ofstream fout("Outputs/output10.txt");

	if (!fout.is_open()) {
		cerr << "Error: Could not open output file." << endl;
		return 1;
	}

	auto start_time = high_resolution_clock::now();

	int num_threads = omp_get_max_threads();

	size_t file_size = fs::file_size(input_file);

	vector<streampos> boundaries(num_threads + 1);
	boundaries[0] = 0;
	boundaries[num_threads] = static_cast<streampos>(file_size);

	{
		ifstream fin(input_file);
		for (int i = 1; i < num_threads; ++i) {
			streampos offset = static_cast<streampos>((file_size / num_threads) * i);
			boundaries[i] = find_word_boundary(fin, offset);
		}
	}

	vector<map<string, int>> local_maps(num_threads);

#pragma omp parallel num_threads(num_threads)
	{
		int thread_id = omp_get_thread_num();
		ifstream local_fin(input_file);
		local_fin.seekg(boundaries[thread_id]);
		string word;
		while (local_fin.tellg() < boundaries[thread_id + 1] && local_fin >> word) {
			word = clean_word(word);
			if (!word.empty()) {
				local_maps[thread_id][word]++;
			}
		}
	}

	map<string, int> global_map;
	for (auto& localMap : local_maps) {
		for (auto& pair : localMap) {
			global_map[pair.first] += pair.second;
		}
	}

	auto stop_time = high_resolution_clock::now();
	auto duration = duration_cast<milliseconds>(stop_time - start_time);

	fout << left << setw(20) << "Word" << "Count" << "\n";
	fout << "------------------------------\n";

	for (auto& word : global_map) {
		fout << left << setw(20) << word.first << word.second << "\n";
	}

	fout << "------------------------------\n";
	fout << "Execution time: " << duration.count() << " milliseconds\n";
}