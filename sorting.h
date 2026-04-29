#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <string>

void printArray(const std::vector<float>& arr, const std::string& label);
void bubbleSortVerbose(std::vector<float> arr);
std::vector<float> bubbleSort(std::vector<float> arr);
void quickSortVerbose(std::vector<float> arr);
void quickSortSilent(std::vector<float>& arr, int low, int high);
void comparePerformance(const std::vector<float>& sample);

#endif