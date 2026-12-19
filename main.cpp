#include "navigation.h"

int main() {

    Graph G;

    int currentLocation = 0;
    int choice;

    initializeMap(G);

    cout << "========================================\n";
    cout << "          TUBE STD VALORANT\n";
    cout << "      MAP & SITE NAVIGATION SYSTEM\n";
    cout << "========================================\n";

    cout << "Map            : Ascent\n";
    cout << "Struktur Data  : Graph & Queue\n";
    cout << "Algoritma      : BFS\n";
    cout << "Starting Point : Attacker Spawn\n";

    do {
        displayMenu();

        cout << "Current Location: "
             << G.vertex[currentLocation].name
             << endl;

        choice = inputNumber("Masukkan pilihan: ");

        switch (choice) {

            case 1:
                displayMap(G);
                break;

            case 2:
                selectSpawn(G, currentLocation);
                break;

            case 3:
                displayCurrentLocation(
                    G, currentLocation
                );
                break;

            case 4:
                movePlayer(G, currentLocation);
                break;

            case 5:
                findShortestRoute(
                    G, currentLocation
                );
                break;

            case 6:
                blockPath(G);
                break;

            case 7:
                unblockPath(G);
                break;

            case 8:
                displayBlockedPaths(G);
                break;

            case 9:
                searchLocation(G);
                break;

            case 10:
                resetRound(G, currentLocation);
                break;

            case 0:
                cout << "\n================================\n";
                cout << "    THANK YOU FOR PLAYING!\n";
                cout << "================================\n";
                break;

            default:
                if (cin.eof()) {
                    return 0;
                }

                cout << "Pilihan tidak valid!\n";
                break;
        }

    } while (choice != 0);

    return 0;
}
