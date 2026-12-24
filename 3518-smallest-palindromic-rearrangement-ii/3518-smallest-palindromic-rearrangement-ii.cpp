
class Solution {
public:
    const long long LIMIT = 1000001;

    long long countPermutations(vector<int>& freq) {
        int remaining = 0;

        for (int x : freq)
            remaining += x;

        long long ways = 1;

        for (int x : freq) {
            if (x == 0) continue;

            int r = min(x, remaining - x);
            long long comb = 1;

            for (int i = 1; i <= r; i++) {
                comb = comb * (remaining - i + 1) / i;

                if (comb >= LIMIT) {
                    comb = LIMIT;
                    break;
                }
            }

            ways *= comb;

            if (ways >= LIMIT)
                return LIMIT;

            remaining -= x;
        }

        return ways;
    }

    string smallestPalindrome(string s, int k) {
        vector<int> freq(26, 0);

        for (char ch : s)
            freq[ch - 'a']++;

        string mid = "";

        vector<int> half(26, 0);

        for (int i = 0; i < 26; i++) {
            half[i] = freq[i] / 2;

            if (freq[i] % 2 == 1)
                mid += char('a' + i);
        }

        if (mid.size() > 1)
            return "";

        if (countPermutations(half) < k)
            return "";

        string left = "";

        for (int pos = 0; pos < s.size() / 2; pos++) {
            for (int i = 0; i < 26; i++) {
                if (half[i] == 0)
                    continue;

                half[i]--;

                long long ways = countPermutations(half);

                if (ways >= k) {
                    left += char('a' + i);
                    break;
                }

                k -= ways;
                half[i]++;
            }
        }

        string right = left;
        reverse(right.begin(), right.end());

        return left + mid + right;
    }
};
