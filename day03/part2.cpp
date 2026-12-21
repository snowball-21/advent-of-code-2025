#include<bits/stdc++.h>
#define int long long
using namespace std;

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);


    freopen("input.txt", "r", stdin);

    string bank;

    int ans=0;

    int taken=12;

    while(cin>>bank)
    {
        int n=bank.length();
        vector<int> d(taken);
        vector<int> last(taken);
        for (int i=0;i<taken;i++)
        {
            d[i]=bank[i]-'0';
            last[i]=i;
        }

        // for(int x:d) cout<<x;
        // cout<<endl;


        for(int i=1;i<n;i++)
        {
            int lasttaken=-1;
            for(int dig=0;dig<taken;dig++)
            {
                if(n-i>=taken-dig && i>lasttaken)
                {
                    if(bank[i]-'0'>d[dig])
                    {
                        for(int j=dig;j<taken;j++)
                        {
                            d[j]=bank[i+j-dig]-'0';
                            last[j]=i+j-dig;
                        }

                        break;
                    }

                    else
                    {
                        lasttaken=last[dig];
                    }
                }
            }
        }

        int cur=0;
        for(int i=0;i<taken;i++)
        {
            cur*=10;
            cur+=d[i];
        }
        // cout<<cur<<endl;

        ans+=cur;


    }

    cout<<ans<<endl;

}