import random
import time

MAX_COUNTRIES = 10
MAX_COLORS = 10
MEASUREMENT_REPEATS = 5

COLOR_NAMES = ["Feher", "Fekete", "Piros", "Kek", "Zold",
               "Sarga", "Narancs", "Lila", "Rozsaszin", "Barna"]

number_of_countries = 4
number_of_colors = 5

adjacency_matrix = []
color_of_country = []
color_prices = []

cheapest_coloring = []
most_expensive_coloring = []
cheapest_price = 0
most_expensive_price = 0
valid_coloring_count = 0


def add_edge(first_country, second_country):
    adjacency_matrix[first_country][second_country] = True
    adjacency_matrix[second_country][first_country] = True


# a) pont - a graf letrehozasa
def create_graph():
    global adjacency_matrix
    adjacency_matrix = []
    for row in range(number_of_countries):
        adjacency_matrix.append([False] * number_of_countries)

    if number_of_countries == 4:
        # fix graf az a) ponthoz
        add_edge(0, 1)
        add_edge(0, 2)
        add_edge(0, 3)
        add_edge(2, 3)
    else:
        # fix seed, hogy a meresek megismetelhetok legyenek
        random.seed(42)
        for first_country in range(number_of_countries):
            for second_country in range(first_country + 1, number_of_countries):
                if random.randint(0, 99) < 35:
                    add_edge(first_country, second_country)


# Megnezi, hogy az adott orszag szine utkozik-e egy korabbi szomszedjaval
def is_color_allowed(country):
    for previous_country in range(country):
        are_neighbours = adjacency_matrix[previous_country][country]
        same_color = color_of_country[previous_country] == color_of_country[country]
        if are_neighbours and same_color:
            return False
    return True


# b) pont - az aktualis szinezes ara
def calculate_price():
    total_price = 0
    for country in range(number_of_countries):
        total_price += color_prices[color_of_country[country]]
    return total_price


# b) pont - minimum es maximum kivalasztasa (kiiras nelkul!)
def process_coloring():
    global cheapest_coloring, most_expensive_coloring
    global cheapest_price, most_expensive_price, valid_coloring_count

    current_price = calculate_price()

    if valid_coloring_count == 0 or current_price < cheapest_price:
        cheapest_price = current_price
        cheapest_coloring = color_of_country.copy()

    if valid_coloring_count == 0 or current_price > most_expensive_price:
        most_expensive_price = current_price
        most_expensive_coloring = color_of_country.copy()

    valid_coloring_count += 1


def reset_results():
    global color_of_country, cheapest_price, most_expensive_price, valid_coloring_count
    valid_coloring_count = 0
    cheapest_price = 0
    most_expensive_price = 0
    color_of_country = [-1] * number_of_countries


# d) pont - rekurziv megoldas (backtracking)
def color_recursive(country):
    for color in range(number_of_colors):
        color_of_country[country] = color

        if is_color_allowed(country):
            if country == number_of_countries - 1:
                process_coloring()
            else:
                color_recursive(country + 1)


# d) pont - iterativ megoldas (backtracking, rekurzio nelkul)
def color_iterative():
    for country in range(number_of_countries):
        color_of_country[country] = -1

    current_country = 0

    while current_country >= 0:
        # a kovetkezo szin kiprobalasa az aktualis orszagnak
        color_of_country[current_country] += 1

        if color_of_country[current_country] >= number_of_colors:
            # elfogytak a szinek: visszalepes az elozo orszagra
            color_of_country[current_country] = -1
            current_country -= 1
        elif is_color_allowed(current_country):
            if current_country == number_of_countries - 1:
                process_coloring()
            else:
                current_country += 1


# d) pont - meres: tobb futas atlaga, kiiras nelkul
def measure_recursive():
    total_milliseconds = 0
    for run in range(MEASUREMENT_REPEATS):
        reset_results()
        start_time = time.perf_counter()
        color_recursive(0)
        end_time = time.perf_counter()
        total_milliseconds += (end_time - start_time) * 1000
    return total_milliseconds / MEASUREMENT_REPEATS


def measure_iterative():
    total_milliseconds = 0
    for run in range(MEASUREMENT_REPEATS):
        reset_results()
        start_time = time.perf_counter()
        color_iterative()
        end_time = time.perf_counter()
        total_milliseconds += (end_time - start_time) * 1000
    return total_milliseconds / MEASUREMENT_REPEATS


def print_adjacency_matrix():
    print("\nSzomszedsagi matrix:")
    for row in range(number_of_countries):
        line = ""
        for column in range(number_of_countries):
            if adjacency_matrix[row][column]:
                line += "1 "
            else:
                line += "0 "
        print(line)


def print_coloring(title, coloring, price):
    print("\n" + title)
    for country in range(number_of_countries):
        color_index = coloring[country]
        print("Orszag " + str(country + 1) + ": " + COLOR_NAMES[color_index]
              + " (" + str(color_prices[color_index]) + ")")
    print("Osszar: " + str(price))


# e) pont - vizualizacio a konzolon
def visualize_coloring(coloring):
    print("\nA graf vizualizacioja")

    print("Csucsok (orszagok):")
    for country in range(number_of_countries):
        print("  [" + str(country + 1) + "] " + COLOR_NAMES[coloring[country]])

    print("Elek (szomszedos orszagok):")
    for first_country in range(number_of_countries):
        for second_country in range(first_country + 1, number_of_countries):
            if adjacency_matrix[first_country][second_country]:
                print("  [" + str(first_country + 1) + "] " + COLOR_NAMES[coloring[first_country]]
                      + " ---- "
                      + "[" + str(second_country + 1) + "] " + COLOR_NAMES[coloring[second_country]])


def main():
    global number_of_countries, number_of_colors, color_prices

    number_of_countries = int(input("Orszagok szama (maximum 10): "))
    number_of_colors = int(input("Szinek szama (maximum 10): "))

    if (number_of_countries < 1 or number_of_countries > MAX_COUNTRIES
            or number_of_colors < 1 or number_of_colors > MAX_COLORS):
        print("Hibas adatok!")
        return

    # b) pont - arak: Feher 10, Fekete 20, ...
    color_prices = []
    for color in range(number_of_colors):
        color_prices.append((color + 1) * 10)

    create_graph()
    print_adjacency_matrix()

    # Rekurziv
    print("\nREKURZIV MEGOLDAS")
    recursive_time = measure_recursive()
    recursive_count = valid_coloring_count

    if recursive_count > 0:
        print_coloring("Legolcsobb szinezes:", cheapest_coloring, cheapest_price)
        print_coloring("Legdragabb szinezes:", most_expensive_coloring, most_expensive_price)
        visualize_coloring(cheapest_coloring)
    else:
        print("Nincs ervenyes szinezes!")
    print("Ervenyes szinezesek szama: " + str(recursive_count))
    print("Atlagos futasi ido (" + str(MEASUREMENT_REPEATS) + " futas): "
          + str(round(recursive_time, 3)) + " ms")

    # Iterativ
    print("\nITERATIV MEGOLDAS")
    iterative_time = measure_iterative()
    iterative_count = valid_coloring_count

    if iterative_count > 0:
        print_coloring("Legolcsobb szinezes:", cheapest_coloring, cheapest_price)
        print_coloring("Legdragabb szinezes:", most_expensive_coloring, most_expensive_price)
    else:
        print("Nincs ervenyes szinezes!")
    print("Ervenyes szinezesek szama: " + str(iterative_count))
    print("Atlagos futasi ido (" + str(MEASUREMENT_REPEATS) + " futas): "
          + str(round(iterative_time, 3)) + " ms")

    if recursive_count != iterative_count:
        print("\nFIGYELEM: a ket megoldas eredmenye nem egyezik!")


main()
