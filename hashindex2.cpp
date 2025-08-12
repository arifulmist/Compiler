#include<bits/stdc++.h>
#define ariful ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
#define lb lower_bound
#define ub upper_bound
#define pb push_back
#define ll long long
#define all(x) x.begin(),x.end()
#define vi vector<long long>
#define asort(ar,n) sort(ar,ar+n)
#define vrsort(vc) sort(vc.rbegin(),vc.rend())
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"
#define Yes cout<<"Yes\n"
#define No cout<<"No\n"
#define p(ans) cout<<(ans)<<"\n"
#define yes cout<<"yes\n"
#define no cout<<"no\n"
#define nl "\n"
#define shesh return 0;
using namespace std;
class symbolinfo{
    public:
    string symbol;
    string type;
};
class symboltable
{
    public:
        int size = 100;
        vector<symboltable> table[100];
        //  vector<vector<symbolinfo>> table;           
        //  symboltable()                              
        //  {
        //      table = vector<vector<symbolinfo>>(this->size);                            
        //  }
        int hash(string s)
        {
            ll sum = 0;
            for (ll i = 0; i < s.size(); i++)
            {
                // ll dig = (int)s[i];
                sum += s[i] << 2;
            }
            ll ind = sum % 100;
            return ind;
        }


};
int main()
{
    ofstream outFile("output.txt");
    ifstream inFile("input.txt");
    symboltable s;
    s.hash("int");
}