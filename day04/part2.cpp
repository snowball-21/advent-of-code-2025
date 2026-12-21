#include<bits/stdc++.h>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    vector<pair<int,int>> help = {{1,0},{-1,0},{1,1},{1,-1},{0,1},{0,-1},{-1,1},{-1,-1}};


    freopen("input.txt", "r", stdin);

    vector<string> graph;

    string newstr;

    while(cin>>newstr) 
    {
        newstr.push_back('.');
        reverse(newstr.begin(),newstr.end());
        newstr.push_back('.');
        reverse(newstr.begin(),newstr.end());
        graph.push_back(newstr);
    }

    newstr=string(graph[0].length(),'.');
    graph.push_back(newstr);
    reverse(graph.begin(),graph.end());
    graph.push_back(newstr);
    reverse(graph.begin(),graph.end());

    int n=graph.size();
    int m=graph[0].length();

    // cout<<n<<' '<<m<<endl;

    vector<vector<int>> arr(n,vector<int> (m,0));
    

    
    

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {

            if(graph[i][j]=='@') 
            {

                for(auto [x,y]: help)
                {
                    arr[i][j]+=(graph[i+x][j+y]=='@');
                    
                }

            }

            
        }
    }

    int ans=0;


    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            if(graph[i][j]=='@')
            {
                if(arr[i][j]<4)
                {
                    //removing process starts

                    queue<pair<int,int>> q;
                    q.push({i,j});
                    graph[i][j]='x';

                    while(!q.empty())
                    {
                        auto [x,y]=q.front();
                        q.pop();
                        ans++;
                        for(auto [a,b]: help)
                        {
                            if(graph[x+a][y+b]=='@')
                            {
                                arr[x+a][y+b]--;
                                if(arr[x+a][y+b]<4)
                                {
                                    graph[x+a][y+b]='x';
                                    q.push({x+a,y+b});
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // for(auto x:graph) cout<<x<<endl;

    cout<<ans<<endl;
    


}