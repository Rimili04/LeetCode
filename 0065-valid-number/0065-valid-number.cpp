class Solution {
public:
    bool isNumber(string s) {
        bool digit = false;
        bool dot = false;
        bool exp = false;

        for (int i = 0; i < s.size(); i++) {
            char ch = s[i];

            if (isdigit(ch)) {
                digit = true;
            }
            else if (ch == '.') {
                if (dot || exp)
                    return false;
                dot = true;
            }
            else if (ch == 'e' || ch == 'E') {
                if (exp || !digit)
                    return false;

                exp = true;
                digit = false;
            }
            else if (ch == '+' || ch == '-') {
                if (i != 0 && s[i - 1] != 'e' && s[i - 1] != 'E')
                    return false;
            }
            else {
                return false;
            }
        }

        return digit;
    }
};