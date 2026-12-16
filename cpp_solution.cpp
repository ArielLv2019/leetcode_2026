#include <string>
#include <vector>
#include <unordered_map>
#include <utility>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string> & strs){
        auto makeKey = [](const string& str) -> string {
            vector<int> cnt(26,0);
            for(char c : str){
                ++cnt[c-'a'];
            }

            string key;
            for(int x : cnt){
                key += "#" + to_string(x);
            }
            return key;
        };

        unordered_map<string, vector<string>> groups;
        groups.reserve(strs.size());
        for(const auto& str : strs){
            groups[makeKey(str)].push_back(str);
        }

        vector<vector<string>> res;
        for (const auto& [_, val] : groups){
            res.push_back(move(val));
        }
        return res;
    }
};