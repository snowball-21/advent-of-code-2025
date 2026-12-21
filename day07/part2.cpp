#include <bits/stdc++.h>

using namespace std;




int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt","r", stdin);

    vector<string> input;
    string str;

    while(getline(cin,str))
    {
        str.push_back('.');
        reverse(str.begin(),str.end());
        str.push_back('.');
        input.push_back(str);
    }

    input.push_back(string(input[0].length(),'.'));

    vector<vector<long long>> dp(input.size(),vector<long long>(input[0].length(),1));
    

    for(int i=input.size()-2;i>=0;i--)
    {
        for(int j=1;j<input[0].length()-1;j++)
        {
            if(input[i][j]=='^')
            {
                dp[i][j]=dp[i+1][j-1]+dp[i+1][j+1];
            }
            else
            {
                dp[i][j]=dp[i+1][j];
            }

            if(input[i][j]=='S')
            {
                cout<<dp[i][j]<<endl;
                return 0;
            }
        }
    }




}

