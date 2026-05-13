#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
struct Edge{
    int src;
    int des;
    int wt;
};
int find(vector<int>& parent,int a){
    return parent[a] = (parent[a]==a) ? a : find(parent,parent[a]);
}
void Union(vector<int>& parent,vector<int>& rank,int a,int b){
    int x = find(parent,a);
    int y = find(parent,b);
    if(x==y) return;
    if(rank[x]>=rank[y]){
        rank[x]++;
        parent[y] = x;
    }else{
        rank[y]++;
        parent[x] = y;
    }
}
bool cmp(Edge a1,Edge b){
    return a1.wt < b.wt;
}
int kruskal(vector<Edge>& k,int n,int e){
    sort(k.begin(),k.end(),cmp);
    vector<int> parent(n+1);
    vector<int> rank(n+1);
    for(int i=0;i<=n;i++){
        parent[i]=i;
        rank[i]=0;
    }
    int i=0;
    int edgecount = 0;
    int ans = 0;
    while(edgecount < n-1 && i < k.size()){
        Edge el = k[i];
        int el1 = find(parent,el.src);
        int el2 = find(parent,el.des);
        if(el1!=el2){
            Union(parent,rank,el.src,el.des);
            ans += el.wt;
            edgecount++;
        }
        i++;
    }
    return ans;
}
int main(){
    int n,e;
    cin>>n>>e;
    vector<Edge> v(e);
    for(int i=0;i<e;i++){
        cin>>v[i].src>>v[i].des>>v[i].wt;
    }
    cout<<endl;
    cout<<kruskal(v,n,e);
    return 0;
}