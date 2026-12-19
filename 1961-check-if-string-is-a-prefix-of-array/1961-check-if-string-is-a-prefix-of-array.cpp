class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n=0;
        for(auto word:words)
        {
            n+=word.length();
        }
        if(n<s.length())
        {
            return false;
        }
        int k=0;
        for(int i=0;i<words.size();i++)
        {
            if(k+words[i].length()>s.length())
            {
                return false;
            }
            for(int j=0;j<words[i].length();j++)
            {

                if(k<s.length() && s[k]!=words[i][j])
                {
                    return false;
                }
                k++;
            }
            if(k==s.length())
            {
                return true;
            }
        }
        return true;
    }
};