#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <utility>

using namespace std;

unordered_map<int, int> getMap(vector<int> nums) {
    unordered_map<int, int> freqMap;
    for (int num: nums) {
        if (freqMap.find(num) == freqMap.end()) {
            freqMap[num] = 1;
        }
        else {
            freqMap[num]++;
        }
    }
    return freqMap;
}

int part1(vector<int> nums) {
    unordered_map<int, int> freqMap = getMap(nums);
    pair<int, int> first(1, 1), second(1, 1), third(1, 1);
    for (const auto& numPair: freqMap) {
        int freq = numPair.second;
        if (freq > first.second) {
            third = second;
            second = first;
            first = numPair;
        }
        else if (freq > second.second) {
            third = second;
            second = numPair;
        }
        else if (freq > third.second) {
            third = numPair;
        }
    }
    return first.first * second.first * third.first;
}

int part2(vector<int> nums) {
    unordered_map<int, int> freqMap = getMap(nums);
    pair<int, int> first(1, 1000), second(1, 1000), third(1, 1000);
    for (const auto& numPair: freqMap) {
        int freq = numPair.second;
        if (freq < first.second) {
            third = second;
            second = first;
            first = numPair;
        }
        else if (freq < second.second) {
            third = second;
            second = numPair;
        }
        else if (freq < third.second) {
            third = numPair;
        }
    }
    return first.first * second.first * third.first;
}

int main() {
    ifstream inputFile;
    inputFile.open("../inputs/day1.txt");
    vector<int> input;
    string line;
    while(getline(inputFile, line)) {
        input.push_back(stoi(line));
    }
    inputFile.close();
    cout << part1(input) << "\n";
    cout << part2(input) << "\n";
}
