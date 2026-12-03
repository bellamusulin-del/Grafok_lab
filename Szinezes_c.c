#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#define MAX_COUNTRIES 10
#define MAX_COLORS 10
#define MEASUREMENT_REPEATS 5

int numberOfCountries = 4;
int numberOfColors = 5;

bool adjacencyMatrix[MAX_COUNTRIES][MAX_COUNTRIES] = { { false } };
int colorOfCountry[MAX_COUNTRIES];
int colorPrices[MAX_COLORS];

const char* colorNames[MAX_COLORS] = {
    "Feher", "Fekete", "Piros", "Kek", "Zold",
    "Sarga", "Narancs", "Lila", "Rozsaszin", "Barna"
};

int cheapestColoring[MAX_COUNTRIES];
int mostExpensiveColoring[MAX_COUNTRIES];
long long cheapestPrice = 0;
long long mostExpensivePrice = 0;
long long validColoringCount = 0;

void addEdge(int firstCountry, int secondCountry)
{
    adjacencyMatrix[firstCountry][secondCountry] = true;
    adjacencyMatrix[secondCountry][firstCountry] = true;
}

// a) pont - a graf letrehozasa
void createGraph()
{
    if (numberOfCountries == 4)
    {
        // fix graf az a) ponthoz
        addEdge(0, 1);
        addEdge(0, 2);
        addEdge(0, 3);
        addEdge(2, 3);
    }
    else
    {
        // fix seed, hogy a meresek megismetelhetok legyenek
        srand(42);
        for (int first = 0; first < numberOfCountries; first++)
        {
            for (int second = first + 1; second < numberOfCountries; second++)
            {
                if (rand() % 100 < 35)
                {
                    addEdge(first, second);
                }
            }
        }
    }
}

// Megnezi, hogy az adott orszag szine utkozik-e egy korabbi szomszedjaval
bool isColorAllowed(int country)
{
    for (int previousCountry = 0; previousCountry < country; previousCountry++)
    {
        bool areNeighbours = adjacencyMatrix[previousCountry][country];
        bool sameColor = colorOfCountry[previousCountry] == colorOfCountry[country];
        if (areNeighbours && sameColor)
        {
            return false;
        }
    }
    return true;
}

// b) pont - az aktualis szinezes ara
long long calculatePrice()
{
    long long totalPrice = 0;
    for (int country = 0; country < numberOfCountries; country++)
    {
        totalPrice += colorPrices[colorOfCountry[country]];
    }
    return totalPrice;
}

// b) pont - minimum es maximum kivalasztasa (kiiras nelkul!)
void processColoring()
{
    long long currentPrice = calculatePrice();

    if (validColoringCount == 0 || currentPrice < cheapestPrice)
    {
        cheapestPrice = currentPrice;
        for (int country = 0; country < numberOfCountries; country++)
        {
            cheapestColoring[country] = colorOfCountry[country];
        }
    }

    if (validColoringCount == 0 || currentPrice > mostExpensivePrice)
    {
        mostExpensivePrice = currentPrice;
        for (int country = 0; country < numberOfCountries; country++)
        {
            mostExpensiveColoring[country] = colorOfCountry[country];
        }
    }

    validColoringCount++;
}

void resetResults()
{
    validColoringCount = 0;
    cheapestPrice = 0;
    mostExpensivePrice = 0;
    for (int country = 0; country < numberOfCountries; country++)
    {
        colorOfCountry[country] = -1;
    }
}

// d) pont - rekurziv megoldas (backtracking)
void colorRecursive(int country)
{
    for (int color = 0; color < numberOfColors; color++)
    {
        colorOfCountry[country] = color;

        if (isColorAllowed(country))
        {
            if (country == numberOfCountries - 1)
            {
                processColoring();
            }
            else
            {
                colorRecursive(country + 1);
            }
        }
    }
}

// d) pont - iterativ megoldas (backtracking, rekurzio nelkul)
void colorIterative()
{
    for (int country = 0; country < numberOfCountries; country++)
    {
        colorOfCountry[country] = -1;
    }

    int currentCountry = 0;

    while (currentCountry >= 0)
    {
        // a kovetkezo szin kiprobalasa az aktualis orszagnak
        colorOfCountry[currentCountry]++;

        if (colorOfCountry[currentCountry] >= numberOfColors)
        {
            // elfogytak a szinek: visszalepes az elozo orszagra
            colorOfCountry[currentCountry] = -1;
            currentCountry--;
        }
        else if (isColorAllowed(currentCountry))
        {
            if (currentCountry == numberOfCountries - 1)
            {
                processColoring();
            }
            else
            {
                currentCountry++;
            }
        }
    }
}

// Ket idopont kozotti kulonbseg milliszekundumban
double getElapsedMilliseconds(LARGE_INTEGER startCounter, LARGE_INTEGER endCounter)
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);

    double elapsedTicks = (double)(endCounter.QuadPart - startCounter.QuadPart);
    return elapsedTicks * 1000.0 / (double)frequency.QuadPart;
}

// d) pont - meres: tobb futas atlaga, kiiras nelkul
double measureRecursive()
{
    double totalMilliseconds = 0;
    for (int run = 0; run < MEASUREMENT_REPEATS; run++)
    {
        resetResults();

        LARGE_INTEGER startCounter;
        LARGE_INTEGER endCounter;

        QueryPerformanceCounter(&startCounter);
        colorRecursive(0);
        QueryPerformanceCounter(&endCounter);

        totalMilliseconds += getElapsedMilliseconds(startCounter, endCounter);
    }
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

double measureIterative()
{
    double totalMilliseconds = 0;
    for (int run = 0; run < MEASUREMENT_REPEATS; run++)
    {
        resetResults();

        LARGE_INTEGER startCounter;
        LARGE_INTEGER endCounter;

        QueryPerformanceCounter(&startCounter);
        colorIterative();
        QueryPerformanceCounter(&endCounter);

        totalMilliseconds += getElapsedMilliseconds(startCounter, endCounter);
    }
    return totalMilliseconds / MEASUREMENT_REPEATS;
}

void printAdjacencyMatrix()
{
    printf("\nSzomszedsagi matrix:\n");
    for (int row = 0; row < numberOfCountries; row++)
    {
        for (int column = 0; column < numberOfCountries; column++)
        {
            if (adjacencyMatrix[row][column])
            {
                printf("1 ");
            }
            else
            {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void printColoring(const char* title, int coloring[], long long price)
{
    printf("\n%s\n", title);
    for (int country = 0; country < numberOfCountries; country++)
    {
        printf("Orszag %d: %s (%d)\n",
            country + 1,
            colorNames[coloring[country]],
            colorPrices[coloring[country]]);
    }
    printf("Osszar: %lld\n", price);
}

// e) pont - vizualizacio a konzolon
void visualizeColoring(int coloring[])
{
    printf("\nA graf vizualizacioja\n");

    printf("Csucsok (orszagok):\n");
    for (int country = 0; country < numberOfCountries; country++)
    {
        printf("  [%d] %s\n", country + 1, colorNames[coloring[country]]);
    }

    printf("Elek (szomszedos orszagok):\n");
    for (int first = 0; first < numberOfCountries; first++)
    {
        for (int second = first + 1; second < numberOfCountries; second++)
        {
            if (adjacencyMatrix[first][second])
            {
                printf("  [%d] %s ---- [%d] %s\n",
                    first + 1, colorNames[coloring[first]],
                    second + 1, colorNames[coloring[second]]);
            }
        }
    }
}

int main()
{
    printf("Orszagok szama (maximum 10): ");
    scanf("%d", &numberOfCountries);
    printf("Szinek szama (maximum 10): ");
    scanf("%d", &numberOfColors);

    if (numberOfCountries < 1 || numberOfCountries > MAX_COUNTRIES ||
        numberOfColors < 1 || numberOfColors > MAX_COLORS)
    {
        printf("Hibas adatok!\n");
        return 0;
    }

    // b) pont - arak: Feher 10, Fekete 20, ...
    for (int color = 0; color < numberOfColors; color++)
    {
        colorPrices[color] = (color + 1) * 10;
    }

    createGraph();
    printAdjacencyMatrix();

    // Rekurziv
    printf("\nREKURZIV MEGOLDAS\n");
    double recursiveTime = measureRecursive();
    long long recursiveCount = validColoringCount;

    if (recursiveCount > 0)
    {
        printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
        printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
        visualizeColoring(cheapestColoring);
    }
    else
    {
        printf("Nincs ervenyes szinezes!\n");
    }
    printf("Ervenyes szinezesek szama: %lld\n", recursiveCount);
    printf("Atlagos futasi ido (%d futas): %.4f ms\n", MEASUREMENT_REPEATS, recursiveTime);

    // Iterativ
    printf("\nITERATIV MEGOLDAS\n");
    double iterativeTime = measureIterative();
    long long iterativeCount = validColoringCount;

    if (iterativeCount > 0)
    {
        printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
        printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
    }
    else
    {
        printf("Nincs ervenyes szinezes!\n");
    }
    printf("Ervenyes szinezesek szama: %lld\n", iterativeCount);
    printf("Atlagos futasi ido (%d futas): %.4f ms\n", MEASUREMENT_REPEATS, iterativeTime);

    if (recursiveCount != iterativeCount)
    {
        printf("\nFIGYELEM: a ket megoldas eredmenye nem egyezik!\n");
    }

    return 0;
}
