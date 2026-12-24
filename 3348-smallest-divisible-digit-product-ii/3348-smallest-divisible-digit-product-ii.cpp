
class Solution {
public:
    string smallestNumber(string num, long long t) {
        int a = 0, b = 0, c = 0, d = 0;

        while (t % 2 == 0) {
            a++;
            t /= 2;
        }
        while (t % 3 == 0) {
            b++;
            t /= 3;
        }
        while (t % 5 == 0) {
            c++;
            t /= 5;
        }
        while (t % 7 == 0) {
            d++;
            t /= 7;
        }

        if (t != 1) return "-1";

        int x[10] = {0, 0, 1, 0, 2, 0, 1, 0, 3, 0};
        int y[10] = {0, 0, 0, 1, 0, 0, 1, 0, 0, 2};
        int z[10] = {0, 0, 0, 0, 0, 1, 0, 0, 0, 0};
        int w[10] = {0, 0, 0, 0, 0, 0, 0, 1, 0, 0};

        int dp[50][35];

        for (int i = 0; i < 50; i++)
            for (int j = 0; j < 35; j++)
                dp[i][j] = 1000;

        dp[0][0] = 0;

        int fx[] = {1, 0, 2, 1, 3, 0};
        int fy[] = {0, 1, 0, 1, 0, 2};

        for (int i = 0; i < 50; i++) {
            for (int j = 0; j < 35; j++) {
                for (int k = 0; k < 6; k++) {
                    int ni = max(0, i - fx[k]);
                    int nj = max(0, j - fy[k]);

                    if (ni == i && nj == j) continue;

                    dp[i][j] = min(dp[i][j], 1 + dp[ni][nj]);
                }
            }
        }

        auto need = [&](int p, int q, int r, int s) {
            p = max(0, p);
            q = max(0, q);
            return dp[p][q] + max(0, r) + max(0, s);
        };

        int n = num.size();

        vector<array<int, 5>> pref(n + 1);
        pref[0] = {0, 0, 0, 0, 0};

        for (int i = 0; i < n; i++) {
            pref[i + 1] = pref[i];

            int digit = num[i] - '0';

            if (digit == 0)
                pref[i + 1][4]++;
            else {
                pref[i + 1][0] += x[digit];
                pref[i + 1][1] += y[digit];
                pref[i + 1][2] += z[digit];
                pref[i + 1][3] += w[digit];
            }
        }

        auto build = [&](int len, int p, int q, int r, int s) {
            string res = "";

            for (int i = 0; i < len; i++) {
                for (int digit = 1; digit <= 9; digit++) {
                    int np = max(0, p - x[digit]);
                    int nq = max(0, q - y[digit]);
                    int nr = max(0, r - z[digit]);
                    int ns = max(0, s - w[digit]);

                    if (need(np, nq, nr, ns) <= len - i - 1) {
                        res += char('0' + digit);
                        p = np;
                        q = nq;
                        r = nr;
                        s = ns;
                        break;
                    }
                }
            }

            return res;
        };

        if (pref[n][4] == 0 &&
            pref[n][0] >= a &&
            pref[n][1] >= b &&
            pref[n][2] >= c &&
            pref[n][3] >= d) {
            return num;
        }

        for (int i = n - 1; i >= 0; i--) {
            if (pref[i][4] > 0) continue;

            for (int digit = num[i] - '0' + 1; digit <= 9; digit++) {
                int p = a - pref[i][0] - x[digit];
                int q = b - pref[i][1] - y[digit];
                int r = c - pref[i][2] - z[digit];
                int s = d - pref[i][3] - w[digit];

                int len = n - i - 1;

                if (need(p, q, r, s) <= len) {
                    return num.substr(0, i) +
                           char('0' + digit) +
                           build(len, p, q, r, s);
                }
            }
        }

        int len = max(n + 1, need(a, b, c, d));

        return build(len, a, b, c, d);
    }
};
