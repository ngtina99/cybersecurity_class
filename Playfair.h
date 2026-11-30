#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include <string>
#include <vector>

struct PlayfairInfo {
    std::vector<int> space_positions;
    std::vector<bool> is_filler;
};

std::string playfairEncode(const std::string& text, const std::string& key, PlayfairInfo& info);

std::string playfairDecode(const std::string& text, const std::string& key, const PlayfairInfo& info);

#endif