
class Solution {
public:
    unordered_set<string> visited;

    bool solve(string& s1, string& s2, int i, int j, int diff) {
        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);

        if (visited.count(key))
            return false;

        visited.insert(key);

        int n = s1.size();
        int m = s2.size();

        if (i == n && j == m)
            return diff == 0;

        // Parse numbers from s1
        if (i < n && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < n && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                if (solve(s1, s2, k + 1, j, diff + num))
                    return true;
            }
        }

        // Parse numbers from s2
        if (j < m && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < m && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                if (solve(s1, s2, i, k + 1, diff - num))
                    return true;
            }
        }

        // Match remaining characters
        if (diff > 0 && j < m && islower(s2[j])) {
            if (solve(s1, s2, i, j + 1, diff - 1))
                return true;
        }

        if (diff < 0 && i < n && islower(s1[i])) {
            if (solve(s1, s2, i + 1, j, diff + 1))
                return true;
        }

        if (diff == 0 && i < n && j < m &&
            islower(s1[i]) && islower(s2[j]) &&
            s1[i] == s2[j]) {
            if (solve(s1, s2, i + 1, j + 1, 0))
                return true;
        }

        return false;
    }

    bool possiblyEquals(string s1, string s2) {
        visited.clear();
        return solve(s1, s2, 0, 0, 0);
    }
};
