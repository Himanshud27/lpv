#include<iostream>
#include<omp.h>
 using namespace std;


 const int MAXV = 200;
 int adj[MAXV][MAXV],deg[MAXV],V;

 void addedge(int u,int v){
    adj[u][deg[u]++] = v;
    adj[v][deg[v]++] = u;
 }



 void seqBFS(int start){
    bool visited[MAXV] = {};
    int queue[MAXV],front = 0, back=0;
    visited[start] = true;
    queue[back++] = start;
    cout<<"Sequential BFS: ";
    while(front<back)
    {
        int node = queue[front++];
        cout<<node<<" ";
        for(int i=0;i<deg[node];i++)
        {
            int v = adj[node][i];
            if(!visited[v])
            {
                visited[v] = true;
                queue[back++] = v;
            }
        }
    }
    cout<<endl;
 }


 void parBFS(int start){
    bool visited[MAXV]={};
    int queue[MAXV],front = 0, back= 0;
    visited[start]= true;
    queue[back++] = start;
    cout<<"Parallel BFS: ";
    while(front<back)
    {
        int node = queue[front++];
        cout<<node<<" ";
        #pragma omp parallel for
        for(int i = 0;i<deg[node];i++)
        {
            int nb = adj[node][i];
            #pragma omp critical
            {
                if(!visited[nb])
                {
                    visited[nb] = true;
                    queue[back++] = nb;
                }
            }
        }
        
    }
    
}


void seqDFSUtil(int node, bool* visited) {
    visited[node] = true;
    cout << node << " ";
    for (int i = 0; i < deg[node]; i++) {
        int nb = adj[node][i];
        if (!visited[nb]) seqDFSUtil(nb, visited);
    }
}



void parDFSUtil(int node, bool* visited) {
    #pragma omp critical
    { visited[node] = true; cout << node << " "; }
    #pragma omp parallel for
    for (int i = 0; i < deg[node]; i++) {
        int nb = adj[node][i];
        bool go = false;
        #pragma omp critical
        { if (!visited[nb]) go = true; }
        if (go) parDFSUtil(nb, visited);
    }
}


 int main(){
     V = 8;
    addedge(0,1); addedge(0,2); addedge(1,3);
    addedge(1,4); addedge(2,5); addedge(2,6); addedge(3,7);

    cout << "Threads: " << omp_get_max_threads() << "\n";

    // ── BFS comparison ───────────────────────────────────────────────────────
    double t1, seqT, parT;

    t1 = omp_get_wtime();
    seqBFS(0);
    seqT = omp_get_wtime() - t1;

    t1 = omp_get_wtime();
    parBFS(0);
    parT = omp_get_wtime() - t1;

    cout << "\nBFS Sequential Time : " << seqT * 1000 << " ms\n";
    cout << "BFS Parallel Time   : " << parT * 1000 << " ms\n";
    cout << "BFS Speedup         : " << seqT / parT << "x\n\n";

    // ── DFS comparison ───────────────────────────────────────────────────────
    bool vis1[MAXV] = {}, vis2[MAXV] = {};

    cout << "Sequential DFS: ";
    t1 = omp_get_wtime();
    seqDFSUtil(0, vis1);
    seqT = omp_get_wtime() - t1;
    cout << "\n";

    cout << "Parallel DFS:   ";
    t1 = omp_get_wtime();
    #pragma omp parallel
    #pragma omp single
    parDFSUtil(0, vis2);
    parT = omp_get_wtime() - t1;
    cout << "\n";

    cout << "DFS Sequential Time : " << seqT * 1000 << " ms\n";
    cout << "DFS Parallel Time   : " << parT * 1000 << " ms\n";
    cout << "DFS Speedup         : " << seqT / parT << "x\n";


    return 0;
    
 }