#include <vector>
#include <unordered_map>

class Solution {
public:
    vector<int> twoSum(vector<int> & nums, int target){
        unordered_map<int, int> seen;
        seen.reserve(nums.size());

        for(int i = 0; i < static_cast<int>(nums.size()); ++i){
            seen[nums[i]] = i;
        }

        for (int i = 0; i < static_cast<int>(nums.size()); ++i){
            int complement = target - nums[i];
            auto it = seen.find(target - nums[i]);
            if(it != seen.end()){
                return {it->seconde, i};
            }
        }

        return {};
    }
}