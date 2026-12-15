#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int> & nums){
        size_t n = nums.size();
        if(n < 3){
            return {};
        }

        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        for(size_t i = 0; i < n - 2; ++i){
            if(nums[i] < 0){
                break;
            }

            // 去重
            if(i > 0 && nums[i] == nums[i-1]){
                continue;
            }

            size_t left = i + 1, right = n - 1;
            int target = -nums[i];
            while(left < right){
                int sum = nums[left] + nums[right];
                if(sum < target){
                    ++left;
                    continue;
                }

                if(sum > target){
                    --right;
                    continue;
                }

                res.emplace_back({nums[i], nums[left], nums[right]});
                //去重
                while(left < right && nums[left] == nums[left+1]){
                    ++left;
                }
                while(left < right && nums[right] == nums[right-1]){
                    ++left;
                }
                ++left;
                --right;
            }
        }

        return res;
    }
};