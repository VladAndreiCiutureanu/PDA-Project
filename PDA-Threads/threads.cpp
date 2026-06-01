#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <iomanip>

using namespace std;
using namespace std::chrono;

void process_byte_chunk(const string& filename, streampos start, streampos end, map<string, int>& local_freq) {
	ifstream fin(filename, ios::binary);
	
	if (!fin.is_open()) {
		return;
	}

	fin.seekg(start);

	streamsize chunk_size = end - start;
	vector<char> buffer(chunk_size);
	fin.read(buffer.data(), chunk_size);

	string current_word;
	current_word.reserve(50); // Reserve space for a word

	for(char c : buffer){
		if (isspace(c)) {
			if (!current_word.empty()) {
				local_freq[current_word]++;
				current_word.clear();
			}
		}
		else if (isalpha(c)) {
			current_word += tolower(c);
		}
	}

	if (!current_word.empty()) {
		local_freq[current_word]++;
	}
}

int main() {
	string filename = "../Inputs/input1.txt";
	ifstream fin(filename, ios::binary);
	ofstream fout("Outputs/output1.txt");

	if (!fin.is_open()) {
		cerr << "Error: Could not open input file. Make sure '" << filename << "' exists." << endl;
		return 1;
	}

	cout << "Calculating byte boundaries...\n";
	auto start_time = high_resolution_clock::now();

	fin.seekg(0, ios::end);
	streampos file_size = fin.tellg();
	fin.seekg(0, ios::beg);

	unsigned int num_threads = thread::hardware_concurrency();
	
	vector<streampos> boundaries;
	boundaries.push_back(0);

	streampos rough_chunk_size = file_size / num_threads;

	for (unsigned int i = 1; i < num_threads; i++) {
		streampos rough_pos = i * rough_chunk_size;
		fin.seekg(rough_pos);

		char c;
		while(fin.get(c) && !isspace(c)) {
			rough_pos += 1;
		}

		boundaries.push_back(rough_pos);
	}

	boundaries.push_back(file_size);
	fin.close();

	vector<thread> threads;
	vector<map<string, int>> local_frequencies(num_threads);

	for (unsigned int i = 0; i < num_threads; i++) {
		threads.emplace_back(process_byte_chunk, filename, boundaries[i], boundaries[i + 1], ref(local_frequencies[i]));
	}

	for (auto& t : threads) {
		t.join();
	}

	map<string, int> global_frequency;
	for (const auto& local_freq : local_frequencies) {
		for (const auto& pair : local_freq) {
			global_frequency[pair.first] += pair.second;
		}
	}

	auto stop_time = high_resolution_clock::now();
	auto duration = duration_cast<milliseconds>(stop_time - start_time);

	fout << left << setw(20) << "Word" << "Count" << "\n";
	fout << "------------------------------\n";

	for (auto& word : global_frequency) {
		fout << left << setw(20) << word.first << word.second << "\n";
	}

	fout << "------------------------------\n";
	fout << "Execution time: " << duration.count() << " milliseconds\n";

	return 0;
}