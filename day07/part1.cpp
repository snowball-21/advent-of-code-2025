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



    // vector<vector<int>> dp(input.size(),vector<int>(input[0].length(),0));
    int ans=0;

    for(int i=1;i<input.size();i++)
    {
        for(int j=1;j<input[0].length()-1;j++)
        {
            if(input[i][j]=='.')
            {
                input[i][j]=input[i-1][j];
            }

            else if(input[i-1][j]=='S' && input[i][j]=='^')
            {
                
                ans++;
                input[i][j-1]='S';
                input[i][j+1]='S';
            }
        }
    }

    cout<<ans<<endl;



}

