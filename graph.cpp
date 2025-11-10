#include <iostream>
#include <fstream>
#include <stack>
#include <queue>
using namespace std;

class graph
{
    public:
        graph( ifstream& gfile );   // constructor
                                   // fill graph from data file
                                   // file is already open
        void bfs( int x );         // breadth-first node order
        void bfssp( int x );       // breadth-first spanning tree
        void dfs( int x );         // depth-first node order
        void dfssp( int x );       // depth-first spanning tree
        void mprint();             // print representation
    private:
        int matrix[100][100];
        int n, e; //n is number of nodes, e is number of edges
};


graph::graph( ifstream& gfile )
{
//this is the constructor
// we need to make sure N is more than 1, less than 100

    int a, b, w; //a is source node, b is destination, and w is weight

    gfile >> n;
    gfile >> e;
    //first number from the file is the number of nodes n
    //second number from the file the number of edges

    for ( int x = 1; x <= n; x++) //set all the known node connections equal to zero
    {
        for (int y = 1; y <= n; y++)
        {
            matrix[x][y] = 0;
        }
    }
    //for the rest of the file, it's just edges and their weights
    for (int i = 0; i < e; i++) //iterates for each edge
    {
        gfile >> a >> b >> w;
        matrix[a][b] = w;
        matrix[b][a] = w;
    }
}

void graph::mprint()
{
    //for loop

    printf("   ");
    for (int i = 1; i <= n; i++)
        printf("%2d ", i);
    printf("\n");


    for (int i = 1; i <= n; i++) //iterate through each node
    {
        printf("%2d ", i);
        for ( int j = 1; j <= n; j++) //prints what nodes it is connected to
        {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}
void graph::bfssp( int x )
{
    queue<int> nodequeue;
    queue<int> parentqueue;
    int mark[100] = {0};

    nodequeue.push(x);
    parentqueue.push(0);

    while (!nodequeue.empty())
    {
        int v = nodequeue.front();
        int parent = parentqueue.front();
        nodequeue.pop();
        parentqueue.pop();

        if (!mark[v])
        {
            if (parent != 0)
            {
                cout << parent << " " << v << endl;
            }
            mark[v] = 1;
            for ( int i = 1; i <= n; i++)
            {
                if ( matrix[v][i] && !mark[i])
                {
                    nodequeue.push(i);
                    parentqueue.push(v);
                }
            }
        }
    }
}

void graph::dfssp( int x )
{
    stack<int> nodestack;
    stack<int> parentstack;
    int mark[100] = {0};

    nodestack.push(x);
    parentstack.push(0);

    while (!nodestack.empty())
    {
        int v = nodestack.top();
        int parent = parentstack.top();
        nodestack.pop();
        parentstack.pop();

        if (!mark[v])
        {
            if (parent != 0)
            {
                cout << parent << " " << v << endl;
            }
            mark[v] = 1;
            for ( int i = n; i >= 1; i--)
            {
                if ( matrix[v][i] && !mark[i])
                {
                    nodestack.push(i);
                    parentstack.push(v);
                }
            }
        }
    }
}


//bfs will use queue
void graph::bfs(int x)
{

    queue<int> bfsqueue;
    int mark[100] = {0};
    bfsqueue.push(x);

    while (!bfsqueue.empty())
    {
        int v = bfsqueue.front();
        bfsqueue.pop();
        if (!mark[v])
        {
            cout << v << endl;
            mark[v] = 1;
            for ( int i = 1; i <= n; i++)
            {
                if ( matrix[v][i] && !mark[i])
                {
                    bfsqueue.push(i);
                }
            }
        }
    }

}

//dfs will use queue
void graph::dfs(int x)
{
    stack<int> dfsstack;
    int mark[100] = {0};
    dfsstack.push(x);

    while (!dfsstack.empty())
    {
        int v = dfsstack.top();
        dfsstack.pop();
        if (!mark[v])
        {
            cout << v << endl;
            mark[v] = 1;
            for ( int i = n; i >= 1; i--)
            {
                if ( matrix[v][i] && !mark[i])
                {
                    dfsstack.push(i);
                }
            }
        }
    }

}

int main( int argc, char *argv[] )
{
    ifstream gfile;

//edit in future



    //checking to see if file was entered on command line
    if ( argc != 2 )
    {
        cout << "File was not supplied\n";
        return 2;
    }

    gfile.open( argv[1] );

    // checking to see if file was opened successfully
    if( ! gfile.is_open() )
    {
        cout << "File could not be opened\n";
        return 3;
    }

    //create graph based on graph description file
    graph g( gfile );



// call bfs and dfs functions here:




    //print the matrix
    g.mprint();
    cout << endl << endl;
    int location;

    //ask for starting location
    cout << "Enter the starting location: ";
    cin >> location;

    // calculate DFS
    cout << "DFS: ";
    g.dfs( location );
    cout << endl << endl;

    //calculate DFS-SP
    cout << "DFSSP: ";
    g.dfssp( location );
    cout << endl << endl;

    //calculate BFS
    cout << "BFS: ";
    g.bfs( location );
    cout << endl << endl;

    //calculate BFS-SP
    cout << "BFSSP: ";
    g.bfssp( location );
    cout << endl << endl;


    return 0;
}
