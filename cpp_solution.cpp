#include <algorithm>
#include <array>
#include <strint>

using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        array<int, 26> freq{};
        int left = 0;
        int maxFreq = 0;
        int longest = 0;

        for(int right = 0; right < static_cast<int>(s.size()); ++right){
            int idx = s[right] - 'A';
            ++freq[idx];

            //更小的maxFreq不会产生最优答案
            maxFreq = max(maxFreq, freq[idx]);

            if(right - left + 1 - maxFreq > k){
                --freq[s[left] - 'A'];
                ++left;
            }

            longest = max(longest, right - left + 1);
        }

        return longest;
    }
};
