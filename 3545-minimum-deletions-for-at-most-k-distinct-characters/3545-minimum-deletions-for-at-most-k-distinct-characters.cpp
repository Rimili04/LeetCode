class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char ch : s) {
            freq[ch - 'a']++;
        }

        vector<int> nums;

        for (int x : freq) {
            if (x > 0)
                nums.push_back(x);
        }

        sort(nums.begin(), nums.end());

        int ans = 0;
        int remove = nums.size() - k;

        for (int i = 0; i < remove; i++) {
            ans += nums[i];
        }

        return ans;
    }
};