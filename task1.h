#pragma once
#include <string>
#include <vector>
#include <unordered_set>

extern std::vector<std::string> votersList;
extern std::unordered_set<size_t> votersHashes;
extern size_t duplicateCount;

size_t customHash(const std::string& surname);
void enrolled(const std::string& filepath);
void unenrolled(const std::string& surname);