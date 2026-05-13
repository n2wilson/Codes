#include<iostream>
#include<vector>
#include<unordered_set>
#include<list>
#include<queue>
using namespace std;
vector<list<int>> graph;
int v;
void add_edge(int src,int dst){
    graph[src].push_back(dst);

}
void topobfs(){
    vector<int> indegree(v,0);
    for(int i=0;i<graph.size();i++){
        for(auto neighbour : graph[i]){
            indegree[neighbour]++;
        }
    }
    queue<int> qu;
    unordered_set<int> vis;
    for(int i=0;i<graph.size();i++){
        if(indegree[i]==0){
            qu.push(i);
            vis.insert(i);
        }
    }
    while(!qu.empty()){
        int node = qu.front();
        qu.pop();
        cout<<node<<" ";
        for(auto neighbour : graph[node]){
            if(!vis.count(neighbour)){
                indegree[neighbour]--;
                if(indegree[neighbour]==0){
                    qu.push(neighbour);
                    vis.insert(neighbour);
                }
            }
            
        }
    }
}
int main(){
    cout<<"Enter vertex : ";
    cin>>v;
    int e;
    cout<<"Enter edges : ";
    cin>>e;
    graph.resize(v,list<int>());
    while(e--){
        int src,dst;
        cin>>src>>dst;
        add_edge(src,dst);
    }
    topobfs();
    return 0;
}