import time  # Idomereshez hasznalt modul

MAX_SIZE = 100


# ------------------------------------------------------------
# Segedfuggvenyek (irasjelek, szokozok kiszurese, kisbetuve alakitas)
# ------------------------------------------------------------

def is_alpha_numeric(character):
    # Igaz, ha a karakter betu vagy szamjegy
    is_lower_letter = character >= "a" and character <= "z"
    is_upper_letter = character >= "A" and character <= "Z"
    is_digit = character >= "0" and character <= "9"

    return is_lower_letter or is_upper_letter or is_digit


def to_lower_character(character):
    # Nagybetut kisbetuve alakit, minden mast valtozatlanul hagy
    if character >= "A" and character <= "Z":
        difference = ord("a") - ord("A")
        lower_character_code = ord(character) + difference
        return chr(lower_character_code)

    return character


# ------------------------------------------------------------
# A FELADAT: Statikus Verem (tomb) + Dinamikus Sor (lancolt lista)
# ------------------------------------------------------------

class StaticStack:
    # Statikus verem: fix meretu listat hasznal

    def __init__(self):
        self.stack_data = [""] * MAX_SIZE
        self.top_index = -1  # -1 azt jelenti, hogy ures a verem

    def push(self, character):
        # A verem tele van
        if self.top_index >= MAX_SIZE - 1:
            return False

        self.top_index = self.top_index + 1
        self.stack_data[self.top_index] = character
        return True

    def pop(self):
        # A verem ures, ures szoveget adunk vissza
        if self.is_empty():
            return ""

        removed_character = self.stack_data[self.top_index]
        self.top_index = self.top_index - 1
        return removed_character

    def is_empty(self):
        return self.top_index == -1


class QueueNode:
    # A dinamikus sor egy eleme (lancolt lista csomopont)

    def __init__(self, character):
        self.data = character
        self.next_node = None


class DynamicQueue:
    # Dinamikus sor: lancolt lista csomopontokat hasznal

    def __init__(self):
        self.front_node = None
        self.rear_node = None

    def enqueue(self, character):
        new_node = QueueNode(character)

        # Ha ures a sor, az uj csomopont az eleje es a vege is
        if self.rear_node is None:
            self.front_node = new_node
            self.rear_node = new_node
            return

        # Kulonben az uj csomopontot a jelenlegi vege moge fuzzuk
        self.rear_node.next_node = new_node
        self.rear_node = new_node

    def dequeue(self):
        # A sor ures, ures szoveget adunk vissza
        if self.is_empty():
            return ""

        removed_character = self.front_node.data
        self.front_node = self.front_node.next_node

        # Ha kiurult a sor, a veget is vissza kell allitani
        if self.front_node is None:
            self.rear_node = None

        return removed_character

    def is_empty(self):
        return self.front_node is None


# ------------------------------------------------------------
# B FELADAT: Dinamikus Verem (lancolt lista) + Statikus Sor (tomb)
# ------------------------------------------------------------

class StackNode:
    # A dinamikus verem egy eleme (lancolt lista csomopont)

    def __init__(self, character):
        self.data = character
        self.next_node = None


class DynamicStack:
    # Dinamikus verem: lancolt lista csomopontokat hasznal

    def __init__(self):
        self.top_node = None

    def push(self, character):
        new_node = StackNode(character)
        new_node.next_node = self.top_node  # az uj csomopont a regi tetore mutat
        self.top_node = new_node            # az uj csomopont lesz a teteje

    def pop(self):
        # A verem ures, ures szoveget adunk vissza
        if self.is_empty():
            return ""

        removed_character = self.top_node.data
        self.top_node = self.top_node.next_node
        return removed_character

    def is_empty(self):
        return self.top_node is None


class StaticQueue:
    # Statikus sor: koros (korkoros) tomb fix merettel

    def __init__(self):
        self.queue_data = [""] * MAX_SIZE
        self.front_index = 0
        self.rear_index = 0
        self.element_count = 0

    def enqueue(self, character):
        # A sor tele van
        if self.element_count >= MAX_SIZE:
            return False

        self.queue_data[self.rear_index] = character
        self.rear_index = (self.rear_index + 1) % MAX_SIZE  # a tomb vegen korbeer
        self.element_count = self.element_count + 1
        return True

    def dequeue(self):
        # A sor ures, ures szoveget adunk vissza
        if self.is_empty():
            return ""

        removed_character = self.queue_data[self.front_index]
        self.front_index = (self.front_index + 1) % MAX_SIZE  # a tomb vegen korbeer
        self.element_count = self.element_count - 1
        return removed_character

    def is_empty(self):
        return self.element_count == 0


# ------------------------------------------------------------
# Fo program
# ------------------------------------------------------------

def main():
    # 1. lepes: bemenet beolvasasa
    input_text = input("Adj meg egy szot / mondatot: ")

    # 2. lepes: idomeres inditasa
    start_time = time.perf_counter()

    # 3. lepes: adatszerkezetek letrehozasa
    stack_a = StaticStack()
    queue_a = DynamicQueue()

    stack_b = DynamicStack()
    queue_b = StaticQueue()

    # 4. lepes: vegigmegyunk a szovegen es feltoltjuk az adatszerkezeteket
    # (csak betuk es szamjegyek, kisbetuve alakitva)
    clean_length = 0
    for current_character in input_text:
        if is_alpha_numeric(current_character):
            clean_character = to_lower_character(current_character)
            clean_length = clean_length + 1

            # A eset feltoltese
            stack_a.push(clean_character)
            queue_a.enqueue(clean_character)

            # B eset feltoltese
            stack_b.push(clean_character)
            queue_b.enqueue(clean_character)

    # 5. lepes: A eset ellenorzese (statikus verem + dinamikus sor)
    loop_count_a = 0
    is_palindrome_a = True
    while not stack_a.is_empty() and not queue_a.is_empty():
        loop_count_a = loop_count_a + 1

        character_from_stack_a = stack_a.pop()
        character_from_queue_a = queue_a.dequeue()

        if character_from_stack_a != character_from_queue_a:
            is_palindrome_a = False
            break

    # 6. lepes: B eset ellenorzese (dinamikus verem + statikus sor)
    loop_count_b = 0
    is_palindrome_b = True
    while not stack_b.is_empty() and not queue_b.is_empty():
        loop_count_b = loop_count_b + 1

        character_from_stack_b = stack_b.pop()
        character_from_queue_b = queue_b.dequeue()

        if character_from_stack_b != character_from_queue_b:
            is_palindrome_b = False
            break

    # 7. lepes: idomeres vege, atszamitas mikroszekundumra
    end_time = time.perf_counter()
    elapsed_seconds = end_time - start_time
    elapsed_microseconds = elapsed_seconds * 1000000

    # 8. lepes: eredmenyek kiirasa
    if is_palindrome_a:
        result_text_a = "Palindrom!"
    else:
        result_text_a = "Nem palindrom!"

    if is_palindrome_b:
        result_text_b = "Palindrom!"
    else:
        result_text_b = "Nem palindrom!"

    print()
    print("--- Eredmenyek ---")
    print("A) eset (Statikus Verem + Dinamikus Sor): " + result_text_a)
    print("   - Elvegzett osszehasonlitasok szama (Ciklusok): " + str(loop_count_a))

    print("B) eset (Dinamikus Verem + Statikus Sor): " + result_text_b)
    print("   - Elvegzett osszehasonlitasok szama (Ciklusok): " + str(loop_count_b))

    print()
    print("--- Teljesitmeny es Bonyolultsag ---")
    print("Mert futasi ido: " + str(round(elapsed_microseconds, 2)) + " mikroszekundum (us)")
    print("Hasznalt konyvtarak: time")
    print("Elmeleti komplexitas:")
    print("   - Idoigeny (Time Complexity): O(N) - ahol N a tiszta karakterek szama (linearis ellenorzes)")
    print("   - Terigeny (Space Complexity): O(N) - a tarolt karakterek szama a veremben es sorban")


# A program innen indul
main()