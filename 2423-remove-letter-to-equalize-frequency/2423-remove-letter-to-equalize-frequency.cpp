class Solution {
public:
    bool equalFrequency(string word) {
        vector<int> freq(26, 0);

        for (char ch : word) {
            freq[ch - 'a']++;
        }

        for (int i = 0; i < 26; i++) {
            if (freq[i] == 0) continue;

            freq[i]--;

            int expected = 0;
            bool valid = true;

            for (int j = 0; j < 26; j++) {
                if (freq[j] == 0) continue;

                if (expected == 0) {
                    expected = freq[j];
                }
                else if (freq[j] != expected) {
                    valid = false;
                    break;
                }
            }

            if (valid) return true;

            freq[i]++;
        }

        return false;
    }
};