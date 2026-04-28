#include <iostream>
using namespace std;
#define max 20

class grp{
public:
    int grp[20][20];
    int v,e,cost;
  void input(){
        cout<<"Enter the number of vertices : "<<endl;
        cin>>v;
        cout<<"Enter Edges : "<<endl;
        cin>>e;

        for(int i=0;i<v;i++){
            for(int j=0;j<v;j++){
                grp[i][j]=0;
            }
        }

        int src,dest;
        cout<<"Enter source---Destination--cost."<<endl;
        for(int i=0;i<e;i++){
            cin>>src>>dest>>cost;
            grp[src][dest]=cost;
            grp[dest][src]=cost;
        }
    }

    void display(){
        cout<<"Matrix "<<endl;
        for(int i=0;i<v;i++){
            cout<<endl;
            for(int j=0;j<v;j++){
                cout<<grp[i][j]<<" ";
            }
        }
    }

    void Dijkstra(int s){

        int r[20][20],mindst,next,i,j,visited[20],distance[20],start,from[20];

        start = s;  
        for(i=0;i<v;i++){
            for(j=0;j<v;j++){
                if(grp[i][j]==0)
                    r[i][j]=999;
                else
                    r[i][j]=grp[i][j];
            }
        }

        for(i=0;i<v;i++){
            visited[i]=0;
            from[i]=start;
            distance[i]=r[start][i];
        }
        distance[start]=0;
        visited[start]=1;

        for(int count=1;count<v;count++){

            mindst=999;

            for(i=0;i<v;i++){
                if(!visited[i] && distance[i]<mindst){
                    mindst=distance[i];
                    next=i;
                }
            }
            visited[next]=1;

            for(i=0;i<v;i++){
                if(!visited[i] && distance[i]>mindst+r[next][i]){   // FIX 3
                    distance[i]=mindst+r[next][i];
                    from[i]=next;
                }}
        }

        for(i=0;i<v;i++){
            cout<<"\nDistance of "<<i<<" from "<<start<<" is "<<distance[i];
            cout<<"\nPath:"<<i;
            j=i;
            while(j!=start){
                j=from[j];
                cout<<"<-"<<j;
            }
            cout<<endl;
        }
    }
};

int main() {

    grp obj;
    int s;

    obj.input();
    obj.display();

    cout<<endl<<"Enter the starting vertex ";
    cin>>s;

    obj.Dijkstra(s);

    return 0;
}

