package com.mycompany.terkepszinezes_java;
import java.util.Random;
import java.util.Scanner;

public class  Terkepszinezes_java{

    static final int MAX_COUNTRIES = 10;
    static final int MAX_COLORS = 10;
    static final int MEASUREMENT_REPEATS = 5;

    static int numberOfCountries = 4;
    static int numberOfColors = 5;

    static boolean[][] adjacencyMatrix = new boolean[MAX_COUNTRIES][MAX_COUNTRIES];
    static int[] colorOfCountry = new int[MAX_COUNTRIES];
    static int[] colorPrices = new int[MAX_COLORS];

    static String[] colorNames = {
        "Feher", "Fekete", "Piros", "Kek", "Zold",
        "Sarga", "Narancs", "Lila", "Rozsaszin", "Barna"
    };

    static int[] cheapestColoring = new int[MAX_COUNTRIES];
    static int[] mostExpensiveColoring = new int[MAX_COUNTRIES];
    static long cheapestPrice = 0;
    static long mostExpensivePrice = 0;
    static long validColoringCount = 0;

    static void addEdge(int firstCountry, int secondCountry) {
        adjacencyMatrix[firstCountry][secondCountry] = true;
        adjacencyMatrix[secondCountry][firstCountry] = true;
    }

    // a) pont - a graf letrehozasa
    static void createGraph() {
        if (numberOfCountries == 4) {
            // fix graf az a) ponthoz
            addEdge(0, 1);
            addEdge(0, 2);
            addEdge(0, 3);
            addEdge(2, 3);
        } else {
            // fix seed, hogy a meresek megismetelhetok legyenek
            Random random = new Random(42);
            for (int first = 0; first < numberOfCountries; first++) {
                for (int second = first + 1; second < numberOfCountries; second++) {
                    if (random.nextInt(100) < 35) {
                        addEdge(first, second);
                    }
                }
            }
        }
    }

    // Megnezi, hogy az adott orszag szine utkozik-e egy korabbi szomszedjaval
    static boolean isColorAllowed(int country) {
        for (int previousCountry = 0; previousCountry < country; previousCountry++) {
            boolean areNeighbours = adjacencyMatrix[previousCountry][country];
            boolean sameColor = colorOfCountry[previousCountry] == colorOfCountry[country];
            if (areNeighbours && sameColor) {
                return false;
            }
        }
        return true;
    }

    // b) pont - az aktualis szinezes ara
    static long calculatePrice() {
        long totalPrice = 0;
        for (int country = 0; country < numberOfCountries; country++) {
            totalPrice += colorPrices[colorOfCountry[country]];
        }
        return totalPrice;
    }

    // b) pont - minimum es maximum kivalasztasa (kiiras nelkul!)
    static void processColoring() {
        long currentPrice = calculatePrice();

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

    static void resetResults() {
        validColoringCount = 0;
        cheapestPrice = 0;
        mostExpensivePrice = 0;
        for (int country = 0; country < numberOfCountries; country++) {
            colorOfCountry[country] = -1;
        }
    }

    // d) pont - rekurziv megoldas (backtracking)
    static void colorRecursive(int country) {
        for (int color = 0; color < numberOfColors; color++) {
            colorOfCountry[country] = color;

            if (isColorAllowed(country)) {
                if (country == numberOfCountries - 1) {
                    processColoring();
                } else {
                    colorRecursive(country + 1);
                }
            }
        }
    }

    // d) pont - iterativ megoldas (backtracking, rekurzio nelkul)
    static void colorIterative() {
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
            } else if (isColorAllowed(currentCountry)) {
                if (currentCountry == numberOfCountries - 1) {
                    processColoring();
                } else {
                    currentCountry++;
                }
            }
        }
    }

    // d) pont - meres: tobb futas atlaga, kiiras nelkul
    static double measureRecursive() {
        double totalMilliseconds = 0;
        for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
            resetResults();
            long startTime = System.nanoTime();
            colorRecursive(0);
            long endTime = System.nanoTime();
            totalMilliseconds += (endTime - startTime) / 1000000.0;
        }
        return totalMilliseconds / MEASUREMENT_REPEATS;
    }

    static double measureIterative() {
        double totalMilliseconds = 0;
        for (int run = 0; run < MEASUREMENT_REPEATS; run++) {
            resetResults();
            long startTime = System.nanoTime();
            colorIterative();
            long endTime = System.nanoTime();
            totalMilliseconds += (endTime - startTime) / 1000000.0;
        }
        return totalMilliseconds / MEASUREMENT_REPEATS;
    }

    static void printAdjacencyMatrix() {
        System.out.println("\nSzomszedsagi matrix:");
        for (int row = 0; row < numberOfCountries; row++) {
            String line = "";
            for (int column = 0; column < numberOfCountries; column++) {
                if (adjacencyMatrix[row][column]) {
                    line += "1 ";
                } else {
                    line += "0 ";
                }
            }
            System.out.println(line);
        }
    }

    static void printColoring(String title, int[] coloring, long price) {
        System.out.println("\n" + title);
        for (int country = 0; country < numberOfCountries; country++) {
            System.out.println("Orszag " + (country + 1) + ": "
                    + colorNames[coloring[country]] + " ("
                    + colorPrices[coloring[country]] + ")");
        }
        System.out.println("Osszar: " + price);
    }

    // e) pont - vizualizacio a konzolon
    static void visualizeColoring(int[] coloring) {
        System.out.println("\nA graf vizualizacioja");

        System.out.println("Csucsok (orszagok):");
        for (int country = 0; country < numberOfCountries; country++) {
            System.out.println("  [" + (country + 1) + "] " + colorNames[coloring[country]]);
        }

        System.out.println("Elek (szomszedos orszagok):");
        for (int first = 0; first < numberOfCountries; first++) {
            for (int second = first + 1; second < numberOfCountries; second++) {
                if (adjacencyMatrix[first][second]) {
                    System.out.println("  [" + (first + 1) + "] " + colorNames[coloring[first]]
                            + " ---- "
                            + "[" + (second + 1) + "] " + colorNames[coloring[second]]);
                }
            }
        }
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        System.out.print("Orszagok szama (maximum 10): ");
        numberOfCountries = scanner.nextInt();
        System.out.print("Szinek szama (maximum 10): ");
        numberOfColors = scanner.nextInt();

        if (numberOfCountries < 1 || numberOfCountries > MAX_COUNTRIES
                || numberOfColors < 1 || numberOfColors > MAX_COLORS) {
            System.out.println("Hibas adatok!");
            return;
        }

        // b) pont - arak: Feher 10, Fekete 20, ...
        for (int color = 0; color < numberOfColors; color++) {
            colorPrices[color] = (color + 1) * 10;
        }

        createGraph();
        printAdjacencyMatrix();

        // Rekurziv
        System.out.println("\nREKURZIV MEGOLDAS");
        double recursiveTime = measureRecursive();
        long recursiveCount = validColoringCount;

        if (recursiveCount > 0) {
            printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
            printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
            visualizeColoring(cheapestColoring);
        } else {
            System.out.println("Nincs ervenyes szinezes!");
        }
        System.out.println("Ervenyes szinezesek szama: " + recursiveCount);
        System.out.println("Atlagos futasi ido (" + MEASUREMENT_REPEATS + " futas): "
                + recursiveTime + " ms");

        // Iterativ
        System.out.println("\nITERATIV MEGOLDAS");
        double iterativeTime = measureIterative();
        long iterativeCount = validColoringCount;

        if (iterativeCount > 0) {
            printColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
            printColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
        } else {
            System.out.println("Nincs ervenyes szinezes!");
        }
        System.out.println("Ervenyes szinezesek szama: " + iterativeCount);
        System.out.println("Atlagos futasi ido (" + MEASUREMENT_REPEATS + " futas): "
                + iterativeTime + " ms");

        if (recursiveCount != iterativeCount) {
            System.out.println("\nFIGYELEM: a ket megoldas eredmenye nem egyezik!");
        }
    }
}
