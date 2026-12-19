#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <iostream>
#include <string>

using namespace std;

const int MAX_LOCATION = 11;


struct Location {
    int id;
    string name;
};

struct Graph {
    Location vertex[MAX_LOCATION];
    bool edge[MAX_LOCATION][MAX_LOCATION];
    bool originalEdge[MAX_LOCATION][MAX_LOCATION];
    int totalVertex;
};

struct Queue {
    int data[MAX_LOCATION];
    int front;
    int rear;
    int count;
};

void createGraph(Graph &G);
void insertVertex(Graph &G, string name);
void insertEdge(Graph &G, int from, int to);
void deleteEdge(Graph &G, int from, int to);

int searchVertex(Graph &G, string name);

bool isConnected(Graph &G, int from, int to);
bool isValidVertex(Graph &G, int id);


void createQueue(Queue &Q);
bool isEmpty(Queue &Q);
bool isFull(Queue &Q);
void enqueue(Queue &Q, int value);
int dequeue(Queue &Q);

void initializeMap(Graph &G);
void displayMap(Graph &G);
void displayLocations(Graph &G);

void selectSpawn(Graph &G, int &currentLocation);
void displayCurrentLocation(Graph &G, int currentLocation);
void movePlayer(Graph &G, int &currentLocation);

void findShortestRoute(Graph &G, int currentLocation);

void blockPath(Graph &G);
void unblockPath(Graph &G);
void resetRound(Graph &G, int &currentLocation);

void searchLocation(Graph &G);
void displayBlockedPaths(Graph &G);

int inputNumber(string message);
void displayMenu();

#endif // NAVIGATION_H_INCLUDED
