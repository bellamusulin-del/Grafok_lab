#include <iostream>
#include <cstdlib>
#include <chrono>
#include <string>
using namespace std;

const int MAX_COUNTRIES = 10;
const int MAX_COLORS = 10;
const int MEASUREMENT_REPEATS = 5;

int numberOfCountries = 4;
int numberOfColors = 5;

bool adjacencyMatrix[MAX_COUNTRIES][MAX_COUNTRIES] = { false };
int colorOfCountry[MAX_COUNTRIES];
int colorPrices[MAX_COLORS];

string colorNames[MAX_COLORS] = {
    "Feher", "Fekete", "Piros", "Kek", "Zold",
    "Sarga", "Narancs", "Lila", "Rozsaszin", "Barna"
};

int cheapestColoring[MAX_COUNTRIES];
int mostExpensiveColoring[MAX_COUNTRIES];
long long cheapestPrice = 0;
long long mostExpensivePrice = 0;
long long validColoringCount = 0;

void addEdge(int firstCountry, int secondCountry) {
    adjacencyMatrix[firstCountry][secondCountry] = true;
    adjacencyMatrix[secondCountry][firstCountry] = true;
}

// a) pont - a graf letrehozasa
void createGraph() {
    if (numberOfCountries == 4) {
        // fix graf az a) ponthoz
        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(0, 3);
        addEdge(2, 3);
    }
    else {
        // fix seed, hogy a meresek megismetelhetok legyenek
        srand(42);
        for (int first = 0; first < numberOfCountries; first++) {
            for (int second = first + 1; second < numberOfCountries; second++) {
                if (rand() % 100 < 35) {
                    addEdge(first, second);
                }
            }
        }
    }
}

// Megnezi, hogy az adott orszag szine utkozik-e egy korabbi szomszedjaval
bool isColorAllowed(int country) {
    for (int previousCountry = 0; previousCountry < country; previousCountry++) {
        bool areNeighbours = adjacencyMatrix[previousCountry][country];
        bool sameColor = colorOfCountry[previousCountry] == colorOfCountry[country];
        if (areNeighbours && sameColor) {
            return false;
        }
    }
    return true;
}

// b) pont - az aktualis szinezes ara
long long calculatePrice() {
    long long totalPrice = 0;
    for (int country = 0; country < numberOfCountries; country++) {
        totalPrice += colorPrices[colorOfCountry[country]];
    }
    return totalPrice;
}

// b) pont - minimum es maximum kivalasztasa (kiiras nelkul!)
void processColoring() {
    long long currentPrice = calculatePrice();

    if (validColoringCount == 0 || currentPrice < cheapestPrice) {
        cheapestPrice = currentPrice;
        for (int country = 0; country < numberOfCountries; country++) {
            cheapestColoring[country] = colorOfCountry[country];
        }
    }

    if (validColoringCount == 0 || currentPrice > mostExpensivePrice) {
        mostExpensivePrice = currentPrice;
        for (int country = 0; country < numberOfCountries; country++) {
            mostExpensiveColoring[country] = colorOfCountry[country];
        }
    }

    validColoringCount++;
}

void resetResults() {
    validColoringCount = 0;
    cheapestPrice = 0;
    mostExpensivePrice = 0;
    for (int country = 0; country < numberOfCountries; country++) {
        colorOfCountry[country] = -1;
    }
}

// d) pont - rekurziv megoldas (backtracking)
void colorRecursive(int country) {
    for (int color = 0; color < numberOfColors; color++) {
        colorOfCountry[country] = color;

        if (isColorAllowed(country)) {
            if (country == numberOfCountries - 1) {
                processColoring();
            }
            else {
                colorRecursive(country + 1);
            }
        }
    }
}

// d) pont - iterativ megoldas (backtracking, rekurzio nelkul)
void colorIterative() {
    for (int country = 0; country < numberOfCountries; country++) {
        colorOfCountry[country] = -1;
    }

    int currentCountry = 0;

    while (currentCountry >= 0) {
        // a kovetkezo szin kiprobalasa az aktualis orszagnak
        colorOfCountry[currentCountry]++;

        if (colorOfCountry[currentCountry] >= numberOfColors) {
            // elfogytak a szinek: visszalepes az elozo orszagra
            colorOfCountry[currentCountry] = -1;
            currentCountry--;
        }
        else if (isColorAllowed(currentCountry)) {
            if (currentCountry == numberOfCountries - 1) {
                processColoring();
            }
            else {
                currentCountry++;
            }
        }
    }
}

// d) pont - meres: tobb futas atlaga, kiiras nelkul
double measureRecursive() {
    double totalMilliseconds = 0;
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        resetResults();
        auto startTime = chrono::steady_clock::now();
        colorRecursive(0);
        auto endTime = chrono::steady_clock::now();
        totalMilliseconds += chrono::duration<double, milli>(endTime - startTime).count();
    }
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

double measureIterative() {
    double totalMilliseconds = 0;
    for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
        resetResults();
        auto startTime = chrono::steady_clock::now();
        colorIterative();
        auto endTime = chrono::steady_clock::now();
        totalMilliseconds += chrono::duration<double, milli>(endTime - startTime).count();
    }
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

void printAdjacencyMatrix() {
    cout << "\nSzomszedsagi matrix:\n";
    for (int row = 0; row < numberOfCountries; row++) {
        for (int column = 0; column < numberOfCountries; column++) {
            cout << adjacencyMatrix[row][column] << " ";
        }
        cout << endl;
    }
}

void printColoring(string title, int coloring[], long long price) {
    cout << "\n" << title << "\n";
    for (int country = 0; country < numberOfCountries; country++) {
        cout << "Orszag " << country + 1 << ": "
            << colorNames[coloring[country]] << " ("
            << colorPrices[coloring[country]] << ")" << endl;
    }
    cout << "Osszar: " << price << endl;
}

// e) pont - vizualizacio a konzolon
void visualizeColoring(int coloring[]) {
    cout << "\nA graf vizualizacioja\n";

    cout << "Csucsok (orszagok):\n";
    for (int country = 0; country < numberOfCountries; country++) {
        cout << "  [" << country + 1 << "] " << colorNames[coloring[country]] << endl;
    }

    cout << "Elek (szomszedos orszagok):\n";
    for (int first = 0; first < numberOfCountries; first++) {
        for (int second = first + 1; second < numberOfCountries; second++) {
            if (adjacencyMatrix[first][second]) {
                cout << "  [" << first + 1 << "] " << colorNames[coloring[first]]
                    << " ---- "
                    << "[" << second + 1 << "] " << colorNames[coloring[second]] << endl;
            }
        }
    }
}

int main() {
    cout << "Orszagok szama (maximum 10): ";
    cin >> numberOfCountries;
    cout << "Szinek szama (maximum 10): ";
    cin >> numberOfColors;

    if (numberOfCountries < 1 || numberOfCountries > MAX_COUNTRIES ||
        numberOfColors < 1 || numberOfColors > MAX_COLORS) {
        cout << "Hibas adatok!" << endl;
        return 0;
    }

    // b) pont - arak: Feher 10, Fekete 20, ...
    for (int color = 0; color < numberOfColors; color++) {
        colorPrices[color] = (color + 1) * 10;
    }

    createGraph();
    printAdjacencyMatrix();

    // Rekurziv
    cout << "\nREKURZIV MEGOLDAS\n";
    double recursiveTime = measureRecursive();
    long long recursiveCount = validColoringCount;

    if (recursiveCount > 0) {
        printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
        printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
        visualizeColoring(cheapestColoring);
    }
    else {
        cout << "Nincs ervenyes szinezes!" << endl;
    }
    cout << "Ervenyes szinezesek szama: " << recursiveCount << endl;
    cout << "Atlagos futasi ido (" << MEASUREMENT_REPEATS << " futas): "
        << recursiveTime << " ms" << endl;

    // Iterativ
    cout << "\nITERATIV MEGOLDAS\n";
    double iterativeTime = measureIterative();
    long long iterativeCount = validColoringCount;

    if (iterativeCount > 0) {
        printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
        printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
    }
    else {
        cout << "Nincs ervenyes szinezes!" << endl;
    }
    cout << "Ervenyes szinezesek szama: " << iterativeCount << endl;
    cout << "Atlagos futasi ido (" << MEASUREMENT_REPEATS << " futas): "
        << iterativeTime << " ms" << endl;

    if (recursiveCount != iterativeCount) {
        cout << "\nFIGYELEM: a ket megoldas eredmenye nem egyezik!" << endl;
    }

    return 0;
}

