class Solution:
    def twoSum(self, nums: list[int], target: int) -> list[int]:
        idx_nums = sorted((num, i) for i, num in enumerate(nums))
        indexed_n= sorted((num, i) for i, num in enumerate(nums))

        left, right = 0, len(idx_nums) - 1
        while left < right:
            left_num, left_idx = idx_nums[left]
            right_num, right_dix = idx_nums[right]
            cur_sum = left_num + right_num

            if cur_sum == target:
                return [left_idx, right_dix] if left_idx < right_dix else [right_dix, left_idx]
            if cur_sum < target:
                left += 1
            else:
                right -= 1

        return []