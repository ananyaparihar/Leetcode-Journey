class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>>adj(n);
        for(int i=0;i<times.size();i++){
            int src=times[i][0]-1;
            int dest=times[i][1]-1;
            int w=times[i][2];
            adj[src].push_back({dest,w});
        }
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        vector<int>dist(n,INT_MAX);
        dist[k-1]=0;
        pq.push({0,k-1});
        while(!pq.empty()){
            pair<int,int>p=pq.top();
            pq.pop();
            int d=p.first;
            int node=p.second;
            if(d>dist[node]){
                continue;
            }
            for(int j=0;j<adj[node].size();j++){
                int neigh=adj[node][j].first;
                int w=adj[node][j].second;
                if(d+w<dist[neigh]){
                    dist[neigh]=d+w;
                    pq.push({d+w,neigh});
                }

            }
        }
        int ans=*max_element(dist.begin(),dist.end());
        if(ans==INT_MAX){
            return -1;
        }
        return ans;
    }
};