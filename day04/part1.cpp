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
    

    int ans=0;

    // for(auto x: graph) cout<<x<<endl;

    
    

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {

            if(graph[i][j]=='@') 
            {
                int temp=0;
                for(auto [x,y]: help)
                {
                    temp+=(graph[i+x][j+y]=='@');
                    
                }
                arr[i][j]=temp;
                if(temp<4) ans++;
            }

            
        }
    }

    // for(int i=1;i<graph.size()-1;i++)
    // {
    //     for(int j=1;j<graph[0].size()-1;j++)
    //     {
    //         if(graph[i][j]=='@')
    //         {
    //             if(arr[i][j]<4)
    //             {
    //                 //removing process starts
    //                 ans++;
    //                 // queue<pair<int,int>> q;
    //                 // q.push({i,j});

    //                 // while(!q.empty())
    //                 // {
    //                 //     auto [x,y]=q.front();
    //                 //     q.pop();
    //                 //     graph[x][y]='x';
    //                 //     ans++;
    //                 //     for(auto [a,b]: help)
    //                 //     {
    //                 //         if(graph[x+a][y+b]=='@')
    //                 //         {
    //                 //             arr[x+a][y+b]--;
    //                 //             if(arr[x+a][y+b]<4)
    //                 //             {
    //                 //                 q.push({x+a,y+b});
    //                 //             }
    //                 //         }
    //                 //     }
    //                 // }
    //             }
    //         }
    //     }
    // }

    // for(auto x:graph) cout<<x<<endl;

    cout<<ans<<endl;
    


}