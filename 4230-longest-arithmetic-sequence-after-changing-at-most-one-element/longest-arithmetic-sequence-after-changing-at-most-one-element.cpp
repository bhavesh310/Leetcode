
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);

        left[0] = 1;
        right[n - 1] = 1;

        // Step 1: Calculate arithmetic lengths from left to right
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Step 2: Calculate arithmetic lengths from right to left
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Step 3: Try replacing the first or last element
        int ans = max(left[n - 2], right[1]) + 1;

        // Step 4: Try replacing every middle element
        for (int i = 1; i < n - 1; i++) {

            int diff = nums[i + 1] - nums[i - 1];

            // Best result by extending only one side
            int curr = max(left[i - 1], right[i + 1]) + 1;

            // Check whether both sides can be joined
            if (diff % 2 == 0) {

                int d = diff / 2;

                int l = 1, r = 1;

                // Can the left arithmetic sequence continue?
                if (i > 1 &&
                    nums[i - 1] - nums[i - 2] == d) {
                    l = left[i - 1];
                }

                // Can the right arithmetic sequence continue?
                if (i + 2 < n &&
                    nums[i + 2] - nums[i + 1] == d) {
                    r = right[i + 1];
                }

                curr = max(curr, l + r + 1);
            }

            ans = max(ans, curr);
        }

        return ans;
    }
};
