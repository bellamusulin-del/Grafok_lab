using System;
using System.Diagnostics;

class MapColoring
{
    const int MaxCountries = 10;
    const int MaxColors = 10;
    const int MeasurementRepeats = 5;

    static int numberOfCountries = 4;
    static int numberOfColors = 5;

    static bool[,] adjacencyMatrix = new bool[MaxCountries, MaxCountries];
    static int[] colorOfCountry = new int[MaxCountries];
    static int[] colorPrices = new int[MaxColors];

    static string[] colorNames = {
        "Feher", "Fekete", "Piros", "Kek", "Zold",
        "Sarga", "Narancs", "Lila", "Rozsaszin", "Barna"
    };

    static int[] cheapestColoring = new int[MaxCountries];
    static int[] mostExpensiveColoring = new int[MaxCountries];
    static long cheapestPrice = 0;
    static long mostExpensivePrice = 0;
    static long validColoringCount = 0;

    static void AddEdge(int firstCountry, int secondCountry)
    {
        adjacencyMatrix[firstCountry, secondCountry] = true;
        adjacencyMatrix[secondCountry, firstCountry] = true;
    }

    // a) pont - a graf letrehozasa
    static void CreateGraph()
    {
        if (numberOfCountries == 4)
        {
            // fix graf az a) ponthoz
            AddEdge(0, 1);
            AddEdge(0, 2);
            AddEdge(0, 3);
            AddEdge(2, 3);
        }
        else
        {
            // fix seed, hogy a meresek megismetelhetok legyenek
            Random random = new Random(42);
            for (int first = 0; first < numberOfCountries; first++)
            {
                for (int second = first + 1; second < numberOfCountries; second++)
                {
                    if (random.Next(100) < 35)
                    {
                        AddEdge(first, second);
                    }
                }
            }
        }
    }

    // Megnezi, hogy az adott orszag szine utkozik-e egy korabbi szomszedjaval
    static bool IsColorAllowed(int country)
    {
        for (int previousCountry = 0; previousCountry < country; previousCountry++)
        {
            bool areNeighbours = adjacencyMatrix[previousCountry, country];
            bool sameColor = colorOfCountry[previousCountry] == colorOfCountry[country];
            if (areNeighbours && sameColor)
            {
                return false;
            }
        }
        return true;
    }

    // b) pont - az aktualis szinezes ara
    static long CalculatePrice()
    {
        long totalPrice = 0;
        for (int country = 0; country < numberOfCountries; country++)
        {
            totalPrice += colorPrices[colorOfCountry[country]];
        }
        return totalPrice;
    }

    // b) pont - minimum es maximum kivalasztasa (kiiras nelkul!)
    static void ProcessColoring()
    {
        long currentPrice = CalculatePrice();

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

    static void ResetResults()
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
    static void ColorRecursive(int country)
    {
        for (int color = 0; color < numberOfColors; color++)
        {
            colorOfCountry[country] = color;

            if (IsColorAllowed(country))
            {
                if (country == numberOfCountries - 1)
                {
                    ProcessColoring();
                }
                else
                {
                    ColorRecursive(country + 1);
                }
            }
        }
    }

    // d) pont - iterativ megoldas (backtracking, rekurzio nelkul)
    static void ColorIterative()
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
            else if (IsColorAllowed(currentCountry))
            {
                if (currentCountry == numberOfCountries - 1)
                {
                    ProcessColoring();
                }
                else
                {
                    currentCountry++;
                }
            }
        }
    }

    // d) pont - meres: tobb futas atlaga, kiiras nelkul
    static double MeasureRecursive()
    {
        double totalMilliseconds = 0;
        for (int run = 0; run < MeasurementRepeats; run++)
        {
            ResetResults();
            Stopwatch stopwatch = Stopwatch.StartNew();
            ColorRecursive(0);
            stopwatch.Stop();
            totalMilliseconds += stopwatch.Elapsed.TotalMilliseconds;
        }
        return totalMilliseconds / MeasurementRepeats;
    }

    static double MeasureIterative()
    {
        double totalMilliseconds = 0;
        for (int run = 0; run < MeasurementRepeats; run++)
        {
            ResetResults();
            Stopwatch stopwatch = Stopwatch.StartNew();
            ColorIterative();
            stopwatch.Stop();
            totalMilliseconds += stopwatch.Elapsed.TotalMilliseconds;
        }
        return totalMilliseconds / MeasurementRepeats;
    }

    static void PrintAdjacencyMatrix()
    {
        Console.WriteLine("\nSzomszedsagi matrix:");
        for (int row = 0; row < numberOfCountries; row++)
        {
            string line = "";
            for (int column = 0; column < numberOfCountries; column++)
            {
                if (adjacencyMatrix[row, column])
                {
                    line += "1 ";
                }
                else
                {
                    line += "0 ";
                }
            }
            Console.WriteLine(line);
        }
    }

    static void PrintColoring(string title, int[] coloring, long price)
    {
        Console.WriteLine("\n" + title);
        for (int country = 0; country < numberOfCountries; country++)
        {
            Console.WriteLine("Orszag " + (country + 1) + ": "
                + colorNames[coloring[country]] + " ("
                + colorPrices[coloring[country]] + ")");
        }
        Console.WriteLine("Osszar: " + price);
    }

    // e) pont - vizualizacio a konzolon
    static void VisualizeColoring(int[] coloring)
    {
        Console.WriteLine("\nA graf vizualizacioja");

        Console.WriteLine("Csucsok (orszagok):");
        for (int country = 0; country < numberOfCountries; country++)
        {
            Console.WriteLine("  [" + (country + 1) + "] " + colorNames[coloring[country]]);
        }

        Console.WriteLine("Elek (szomszedos orszagok):");
        for (int first = 0; first < numberOfCountries; first++)
        {
            for (int second = first + 1; second < numberOfCountries; second++)
            {
                if (adjacencyMatrix[first, second])
                {
                    Console.WriteLine("  [" + (first + 1) + "] " + colorNames[coloring[first]]
                        + " ---- "
                        + "[" + (second + 1) + "] " + colorNames[coloring[second]]);
                }
            }
        }
    }

    static void Main()
    {
        Console.Write("Orszagok szama (maximum 10): ");
        numberOfCountries = int.Parse(Console.ReadLine());
        Console.Write("Szinek szama (maximum 10): ");
        numberOfColors = int.Parse(Console.ReadLine());

        if (numberOfCountries < 1 || numberOfCountries > MaxCountries ||
            numberOfColors < 1 || numberOfColors > MaxColors)
        {
            Console.WriteLine("Hibas adatok!");
            return;
        }

        // b) pont - arak: Feher 10, Fekete 20, ...
        for (int color = 0; color < numberOfColors; color++)
        {
            colorPrices[color] = (color + 1) * 10;
        }

        CreateGraph();
        PrintAdjacencyMatrix();

        // Rekurziv
        Console.WriteLine("\nREKURZIV MEGOLDAS");
        double recursiveTime = MeasureRecursive();
        long recursiveCount = validColoringCount;

        if (recursiveCount > 0)
        {
            PrintColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
            PrintColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
            VisualizeColoring(cheapestColoring);
        }
        else
        {
            Console.WriteLine("Nincs ervenyes szinezes!");
        }
        Console.WriteLine("Ervenyes szinezesek szama: " + recursiveCount);
        Console.WriteLine("Atlagos futasi ido (" + MeasurementRepeats + " futas): "
            + recursiveTime + " ms");

        // Iterativ
        Console.WriteLine("\nITERATIV MEGOLDAS");
        double iterativeTime = MeasureIterative();
        long iterativeCount = validColoringCount;

        if (iterativeCount > 0)
        {
            PrintColoring("Legolcsobb szinezes:", cheapestColoring, cheapestPrice);
            PrintColoring("Legdragabb szinezes:", mostExpensiveColoring, mostExpensivePrice);
        }
        else
        {
            Console.WriteLine("Nincs ervenyes szinezes!");
        }
        Console.WriteLine("Ervenyes szinezesek szama: " + iterativeCount);
        Console.WriteLine("Atlagos futasi ido (" + MeasurementRepeats + " futas): "
            + iterativeTime + " ms");

        if (recursiveCount != iterativeCount)
        {
            Console.WriteLine("\nFIGYELEM: a ket megoldas eredmenye nem egyezik!");
        }
    }
}
