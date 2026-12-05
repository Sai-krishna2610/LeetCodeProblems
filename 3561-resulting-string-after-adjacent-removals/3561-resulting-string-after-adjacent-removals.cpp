
class Solution {
public:
    string resultingString(string s) {
        stack<char> st;

        for (int i = 0; i < s.size(); i++) {
            char current = s[i];

            if (!st.empty() &&
                (abs(st.top() - current) == 1 ||
                 abs(st.top() - current) == 25)) {
                st.pop();
            }
            else {
                st.push(current);
            }
        }

        string ans = "";

        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
