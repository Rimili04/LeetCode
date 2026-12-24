
class Solution {
public:
    string smallestPalindrome(string s) {
        vector<int> freq(26, 0);

        for (char ch : s)
            freq[ch - 'a']++;

        string half = "";
        string mid = "";

        for (int i = 0; i < 26; i++) {
            half += string(freq[i] / 2, 'a' + i);

            if (freq[i] % 2 == 1)
                mid += char('a' + i);
        }

        string rev = half;
        reverse(rev.begin(), rev.end());

        return half + mid + rev;
    }
};
