/*
 * Copyright Kardium Inc. 2024.
 */

#include "MoleGuide.cpp" // changed
#include <vector>
#include <iostream>
#include <unordered_map>
using namespace std; 
#define INFINITY 2147483640

static Route route;

/*
summary: Creates weighted adjacency matrix from the connected map nodes for graph algorithms
input: none
output: void - populates adjMatDW with travel times between directly connected locations
*/
int adjMatDW[10][10] = {
        {INFINITY, 2, INFINITY, INFINITY, 3, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY}, // a (Entrance) to *
        {2, INFINITY, 2, INFINITY, INFINITY, INFINITY, INFINITY, 2, INFINITY, INFINITY}, // b (Slide) to *
        {INFINITY, 3, INFINITY, 1, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY}, // c (School) to *
        {INFINITY, INFINITY, INFINITY, INFINITY, 2, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY}, // d (Playground) to *
        {3, INFINITY, INFINITY, INFINITY, INFINITY, 1, INFINITY, INFINITY, INFINITY, INFINITY}, // e (Community Centre) to *        
        {INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, 1, INFINITY, INFINITY, INFINITY}, // f (Market) to * 
        {INFINITY, INFINITY, INFINITY, INFINITY, 1, INFINITY, INFINITY, INFINITY, INFINITY, 1}, // g (Public Works) to *
        {INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, 4, INFINITY, INFINITY, 1, INFINITY}, // h (Pool) to *
        {INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, 2}, // i (Museum) to *
        {INFINITY, INFINITY, 5, INFINITY, INFINITY, INFINITY, INFINITY, INFINITY, 3, INFINITY} // j (Theatre) to *
    };

/*
summary: Initializes other variables and data structures with public scope
input: -
output: -
*/
struct MapNode {
  char data;
  struct MapNode* N;
  struct MapNode* E;
  struct MapNode* S;
  struct MapNode* W;
};
struct MapNode* mapHead;
char letters[10] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

struct MapNode* mapNodeInit(int x){
    struct MapNode* nodea = (struct MapNode*)malloc(sizeof(struct MapNode));
    nodea->data = letters[x];
    nodea->N = 0;
    nodea->E = 0;
    nodea->S = 0;
    nodea->W = 0;
    return nodea;
}
void printMapNodeStruct(char compass){
  struct MapNode* temp = mapHead;
  cout << endl;
  while(temp != 0){
      cout << temp->data << " ";
      if(compass == 'N') temp = temp->N;
      if(compass == 'E') temp = temp->E;
      if(compass == 'S') temp = temp->S;
      if(compass == 'W') temp = temp->W;
  }
  cout << endl;
}
    
int nv = size(adjMatDW);
vector<vector<int>> adjList(nv);
struct MapNode* b;
struct MapNode* a;
struct MapNode* c;
struct MapNode* h;
struct MapNode* e;
struct MapNode* d;
struct MapNode* g;
struct MapNode* f;
struct MapNode* j;
struct MapNode* i;
int dist[10];

unordered_map<Location, pair<Direction, int>> cavein;

void initGuide() {
    /*
    summary: Initializes the complete guide system including map nodes, adjacency matrix, and adjacency lists
    input: none
    output: void - sets up global data structures for pathfinding
    */
    /*summary: Sets up individual map nodes with their directional connections (North, South, East, West pointers)
    input: none  
    output: void - populates the global map array with interconnected nodes
    */
    a = mapNodeInit(0); // b -> a Entrance
    b = mapNodeInit(1); // b b Slide
    c = mapNodeInit(2); // b -> c School
    d = mapNodeInit(3); // e -> d Playground
    e = mapNodeInit(4); // a -> e Community Centre
    f = mapNodeInit(5); // e -> f Market
    g = mapNodeInit(6); // e -> g Public Works
    h = mapNodeInit(7); // b -> h Pool
    i = mapNodeInit(8); // j -> i Museum 
    j = mapNodeInit(9); // c -> j Theatre

    // shift to h Pool
    mapHead = h; // h -> b Slide
    mapHead->E = f; // h -> f Market East
    mapHead->S = i; // h -> i Museum 
    
    // shift to i Museum
    mapHead = mapHead->S; // move ~S
    //mapHead->W = h; // i -> h Pool West
    mapHead->E = j; // i -> j Theatre East
    
    // shift to j Theatre
    mapHead = mapHead->E; // move ~E
    mapHead->N = c; // j -> c School North
   // mapHead->W = g; // j -> g Public Works
    mapHead->S = i;
    
    // shift to c School
    mapHead = mapHead->N; // move ~N
    mapHead->W = b; // c -> b Slide West
    mapHead->S = d; // c -> d Playground
    
    // shift to d Playground 
    mapHead = mapHead->S; // move ~S
    mapHead->S = e; // d -> e Community Centre South
    // mapHead->N = c; // d -> c School
    
    // shift to e Community Centre
    mapHead = mapHead->S; // move ~S
    mapHead->N = a; // e -> a Entrance by N
    // mapHead->E = d;
    //mapHead->S = g;
    mapHead->W = f;
    
    // shift to a Entrance
    mapHead = mapHead->N; // move ~N
    mapHead->E = e;
    mapHead->N = b; // a -> b Slide 
    
    // shift to b Slide
    mapHead = mapHead->N; // move ~N
    mapHead = b;
    mapHead->E = a;
    mapHead->N = c;
    mapHead->S = h;
    
    //SHIFT
    mapHead = mapHead->E; // from b Slide -> a Entrance
    mapHead = mapHead->E; // from a Entrance -> e Community Centre 
    mapHead = mapHead->W; // from e Community Centre ~moveW    // shift to f Market

    //MARKET
    mapHead->E = g; // f -> g Public Works
    //mapHead->N = e; // f -> e Community Centre North
    //mapHead->S = h; // f -> h Pool
    
    // shift to g Public Works
    mapHead = mapHead->E; // move ~E
    mapHead->N = e; // g -> e Community Centre
    mapHead->S = j; // g -> j Theatre South
    //mapHead->W = f; // g -> f Market
    
  
    /*
    summary: Builds adjacency list representation from the adjacency matrix for efficient graph traversal
    input: none
    output: void - populates adjList vector with neighboring vertices for each location
    */
    // get adjList
    int nv = 10;
    for(int i = 0; i < nv; i++){
        for(int j = 0; j < nv; j++){
            if(adjMatDW[i][j] != INFINITY) adjList[i] = {i, adjMatDW[i][j]};
        }
    } 
    // for(int i = 0; i < size(adjList); i++){
    //     cout << endl;
    //     for(int j = 0; j < size(adjList[0]); j++){
    //         cout << adjList[i][j]<< " " << endl;
    //     }
    //     cout << endl;
    // }
    
}

int findminv(int dist[], bool visited[]) {
    int minv = -1;;
    for(int i = 0; i < 10; i++) {
        if(!visited[i] && (minv == -1 || dist[i] < dist[minv])) minv = i;
    }
    return minv;
}

void helper(int dist[], bool visited[], int parent[], int processed) {
    if(processed == 10) return;
    int u = findminv(dist, visited);
    if(u == -1 || dist[u] == INFINITY) return;
    visited[u] = true;
    for(int v = 0; v < 10; v++) {
        if(!visited[v] && adjMatDW[u][v] != INFINITY) {
            int newdist = dist[u] + adjMatDW[u][v];
            if(newdist < dist[v]) {
                dist[v] = newdist;
                parent[v] = u;
            }
        }
    }
    helper(dist, visited, parent, processed + 1);
}


vector<int> dijkstra(int start, int end) {
    /*
    summary: Implements Dijkstra's shortest path algorithm to find optimal route between two locations
    input: Location start - starting location, Location finish - destination location
    output: vector<int> - path from finish to start (reversed order) containing location indices
    - this algorithm was adapted from  online (resources)
    */
    bool visited[10];
    int parent[10];
    for(int i = 0; i < size(parent); i++) {
        dist[i] = INFINITY;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[start] = 0;
    helper(dist, visited, parent, 0);
    vector<int> path;
    int current = end;
    while(current != -1) {
        path.push_back(current);
        current = parent[current];
    }
    return path;
}

string toString(Location loc)
{
    switch (loc)
    {
        case Entrance:   return "Entrance";
        case Slide:   return "Slide";
        case School: return "School";
        case Playground:   return "Playground";
        case Community_Centre:   return "Community_Centre";
        case Market: return "Market";
        case Public_Works:   return "Public_Works";
        case Pool:   return "Pool";
        case Museum: return "Museum";
        case Theatre: return "Theatre";
        default:      return "[Unknown Location]";
    }
}

struct MapNode* toMap(Location loc)
{   
    /*
    summary: Converts Location enum to corresponding MapNode pointer for graph operations
    input: Location loc - location enum value
    output: struct MapNode* - pointer to the corresponding map node structure
    */
    switch (loc)
    {
        case Entrance:   return a;
        case Slide:   return b;
        case School: return c;
        case Playground:   return d;
        case Community_Centre:   return e;
        case Market: return f;
        case Public_Works:   return g;
        case Pool:   return h;
        case Museum: return i;
        case Theatre: return j;
        default: return NULL;
    }
}

struct MapNode* fromStringToMap(char loc)
{
    switch (loc)
    {
        case 'a':   return a;
        case 'b':   return b;
        case 'c': return c;
        case 'd':   return d;
        case 'e':   return e;
        case 'f': return f;
        case 'g':   return g;
        case 'h':   return h;
        case 'i': return i;
        case 'j': return j;
        default: return NULL;
    }
}

Location fromStringToLocation(char loc)
{
    switch (loc)
    {
        case 'a':   return Entrance;
        case 'b':   return Slide;
        case 'c': return School;
        case 'd':   return Playground;
        case 'e':   return Community_Centre;
        case 'f': return Market;
        case 'g':   return Public_Works;
        case 'h':   return Pool;
        case 'i': return Museum;
        default: return Theatre;
        
    }
}

Direction stringToDirection(string sdir) {
    if (sdir == "East") return East;
    if (sdir == "North") return North;
    if (sdir == "West") return West;
    return South;
}

string directionToString(Direction dir) {
    switch (dir)
    {
        case North:   return "North";
        case East:   return "East";
        case South: return "South";
        case West:   return "West";
        default: return NULL;
    }
}

const Route& findRoute(Location start, Location finish) {
    /**
    * Finds the fastest route from the starting location to
    * the finishing location.
    *
    * @param start The location to start from.
    * @param finish The location to finish at.
    * @return the route found. If multiple routes are possible
    * then no route shall be shorter than this one. If the
    * destination is unreachable then the result shall be a
    * null-route. The result will be overwritten on the next
    * call to findRoute().
    */
    vector<int> path = dijkstra(start, finish);
    path = vector<int>(path.rbegin(), path.rend());
    const int sp = size(path);
    int travelTimeMinutes = dist[finish];
    Route temp = {sp, travelTimeMinutes, {}};
    if (path.empty() || dist[finish] == INFINITY) {
        static Route emptyRoute = {0, 0, {}};
        return emptyRoute;
    }

    for(int i = 0; i < size(path)-1; i++){
        Location loc = static_cast<Location>(path[i]);
        string locationS = toString(loc);
        struct MapNode* onMap = toMap(loc);
        Location nextLoc = static_cast<Location>(path[i+1]);
        struct MapNode* onMapL = toMap(nextLoc);
        string dir1_2;
        if(onMap -> E == onMapL) dir1_2 = "East";
        else if(onMap -> W == onMapL) dir1_2 = "West";
        else if(onMap -> S == onMapL) dir1_2 = "South";
        else if(onMap -> N == onMapL) dir1_2 = "North";
        if (i < size(path)-2){
            temp.waypoints[i] = {loc, stringToDirection(dir1_2)};
        }else{
            temp.waypoints[i] = {loc, stringToDirection(dir1_2)};
            temp.waypoints[i+1] = {nextLoc, FINISH};
        }
    }
    route = temp;
    return route;
}


int reportCaveIn(Location nearby, Direction direction) {
    /**
    * Reports the collapse of a tunnel. Subsequent calls
    * to {@link #findRoute()} will avoid this tunnel.
    *
    * @param nearby A location nearby the collapsed tunnel.
    * @param direction The direction of the collapsed tunnel from the
    * location.
    * @returns zero if successful, non-zero if there is no tunnel at the
    * specified location and direction, or the specified tunnel cannot be
    * entered from that direction.
    */

    // identify what direction & who is a neighbor
    struct MapNode* onMap = toMap(nearby);
    string dir1_2 = directionToString(direction);
    struct MapNode* onMapnbr;
    Location nbrloc;
    Direction dir2_1;
    int returnKey;
    if(dir1_2 == "East" && onMap->E != NULL) {
        onMapnbr = fromStringToMap(onMap->E->data);
        nbrloc = fromStringToLocation(onMap->E->data);
        returnKey = 0;
    }else if (onMap->E == NULL && dir1_2 == "East"){
        returnKey = INFINITY;
        return returnKey;
    }
    if(dir1_2 == "West" && onMap->W != NULL) {
        onMapnbr = fromStringToMap(onMap->W->data);
        nbrloc = fromStringToLocation(onMap->W->data);
        returnKey = 0;
    }else if (onMap->W == NULL && dir1_2 == "West"){
        returnKey = INFINITY;
        return returnKey;
    }
    if(dir1_2 == "South" && onMap->S != NULL) {
        onMapnbr = fromStringToMap(onMap->S->data);
        nbrloc = fromStringToLocation(onMap->S->data);
        returnKey = 0;
    }else if (onMap->S == NULL && dir1_2 == "South"){
        returnKey = INFINITY;
        return returnKey;
    }
    if(dir1_2 == "North" && onMap->N != NULL) {
        onMapnbr = fromStringToMap(onMap->N->data);
        nbrloc = fromStringToLocation(onMap->N->data);
        returnKey = 0;
    }else if (onMap->N == NULL && dir1_2 == "North"){
        returnKey = INFINITY;
        return returnKey;
    }
    // map of 3 pairs storing nearby, direction, time * 2 potentially
    if(onMapnbr -> E == onMap && onMap->E != NULL) dir2_1 = stringToDirection("East");
    else if(onMapnbr -> W == onMap && onMapnbr->E != NULL) dir2_1 = stringToDirection("West");
    else if(onMapnbr -> S == onMap && onMapnbr->E != NULL) dir2_1 = stringToDirection("South");
    else if(onMapnbr -> N == onMap && onMapnbr->E != NULL) dir2_1 = stringToDirection("North");
    // Inserting elements into the vector using make_pair().
    if(onMapnbr != NULL && onMap != NULL) cavein.insert({nearby, make_pair(direction, adjMatDW[(int)nearby][(int)nbrloc])});
    if(onMapnbr != NULL && onMap != NULL) cavein.insert({nbrloc, make_pair(dir2_1, adjMatDW[(int)nbrloc][(int)nearby])});
    // change adjMatDW temporarily
    if(onMapnbr != NULL && onMap != NULL) adjMatDW[(int)nearby][(int)nbrloc] = INFINITY;
    if(onMapnbr != NULL && onMap != NULL) adjMatDW[(int)nbrloc][(int)nearby] = INFINITY;
    // re-run adjacencyList
    /*
    summary: Builds adjacency list representation from the adjacency matrix for efficient graph traversal
    input: none
    output: void - populates adjList vector with neighboring vertices for each location
    */
    int nv = 10;
    for(int i = 0; i < nv; i++){
        for(int j = 0; j < nv; j++){
            if(adjMatDW[i][j] != INFINITY) adjList[i] = {i, adjMatDW[i][j]};
        }
    } 
    return returnKey;
}


int reportCaveInCleared(Location nearby, Direction direction) {
    /**
    * Reports that a collapsed tunnel has been repaired. Subsequent
    * calls to {@link #findRoute()} will no longer avoid this tunnel.
    *
    * @param nearby A location nearby the repaired tunnel.
    * @param direction The direction of the repaired tunnel from the
    * location.
    * @returns zero if successful, non-zero if there is no tunnel at the
    * specified location and direction, or the specified tunnel cannot be
    * entered from that direction.
    */
    
    struct MapNode* onMap = toMap(nearby);
    string dir1_2 = directionToString(direction);
    struct MapNode* onMapnbr;
    Location nbrloc;
    Direction dir2_1;
    int returnKey;
    if(dir1_2 == "East" && onMap->E != NULL) {
        nbrloc = fromStringToLocation(onMap->E->data);
    }
    else if(dir1_2 == "West" && onMap->W != NULL) {
        nbrloc = fromStringToLocation(onMap->W->data);
    }
    else if(dir1_2 == "South" && onMap->S != NULL) {
        nbrloc = fromStringToLocation(onMap->S->data);
    }
    else if(dir1_2 == "North" && onMap->N != NULL) {
        nbrloc = fromStringToLocation(onMap->N->data);
    }
    
    if(dir1_2 == "East" && onMap->E == NULL){
        returnKey = INFINITY;
    }
    if(dir1_2 == "West" && onMap->W == NULL){
        returnKey = INFINITY;
    }
    if(dir1_2 == "South" && onMap->S == NULL){
        returnKey = INFINITY;
    }
    if(dir1_2 == "North" && onMap->N == NULL){
        returnKey = INFINITY;
    }
    
    //change adjMatDW
    if(onMapnbr != NULL && onMap != NULL && returnKey != INFINITY) {
        adjMatDW[nearby][nbrloc] = cavein[nearby].second;
        cavein.erase(nearby);
        returnKey= 0;
    }
    if(onMapnbr != NULL && onMap != NULL && returnKey != INFINITY) {
        adjMatDW[nbrloc][nearby] = cavein[nbrloc].second;
        cavein.erase(nbrloc);
        returnKey = 0;
    }
    //re-run adjacencyList
    /*
    summary: Builds adjacency list representation from the adjacency matrix for efficient graph traversal
    input: none
    output: void - populates adjList vector with neighboring vertices for each location
    */
    int nv = 10;
    for(int i = 0; i < nv; i++){
        for(int j = 0; j < nv; j++){
            if(adjMatDW[i][j] != INFINITY) adjList[i] = {i, adjMatDW[i][j]};
        }
    } 
    return returnKey;
}