class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int sourceLength = s.size(), targetLength = t.size();

        if (sourceLength > targetLength) 
        {
            return false;
        }

        int previousIndex =-1;
        int currentIndex = -1;

        for (char ch : s) 
        {
            while (currentIndex + 1 < targetLength && t[currentIndex + 1] != ch) 
            {
                currentIndex++;
            }

            currentIndex=min(previousIndex + 1, currentIndex + 1);

            while (previousIndex + 1 < targetLength && t[previousIndex + 1] != ch) 
            {
                previousIndex++;
            }

            previousIndex++;

            if (currentIndex>= targetLength) 
            {
                return false;
            }
        }

        return true;
    }
};