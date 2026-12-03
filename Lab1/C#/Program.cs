using System;
using System.Diagnostics; // Needed for the Stopwatch (time measurement)

namespace PalindromeChecker
{
    
    // TASK A: Static Stack (array) + Dynamic Queue (linked list)
 

    // Static stack: uses a fixed-size array
    class StaticStack
    {
        private const int MaxSize = 100;
        private char[] stackData;
        private int topIndex;

        public StaticStack()
        {
            stackData = new char[MaxSize];
            topIndex = -1; // -1 means the stack is empty
        }

        public bool Push(char character)
        {
            // Stack is full
            if (topIndex >= MaxSize - 1)
            {
                return false;
            }

            topIndex = topIndex + 1;
            stackData[topIndex] = character;
            return true;
        }

        public char Pop()
        {
            // Stack is empty, return the "null character"
            if (IsEmpty())
            {
                return '\0';
            }

            char removedCharacter = stackData[topIndex];
            topIndex = topIndex - 1;
            return removedCharacter;
        }

        public bool IsEmpty()
        {
            return topIndex == -1;
        }
    }

    // One node of the dynamic queue (linked list element)
    class QueueNode
    {
        public char Data;
        public QueueNode Next;

        public QueueNode(char character)
        {
            Data = character;
            Next = null;
        }
    }

    // Dynamic queue: uses linked list nodes
    class DynamicQueue
    {
        private QueueNode frontNode;
        private QueueNode rearNode;

        public DynamicQueue()
        {
            frontNode = null;
            rearNode = null;
        }

        public void Enqueue(char character)
        {
            QueueNode newNode = new QueueNode(character);

            // If the queue is empty, the new node is both front and rear
            if (rearNode == null)
            {
                frontNode = newNode;
                rearNode = newNode;
                return;
            }

            // Otherwise attach the new node after the current rear
            rearNode.Next = newNode;
            rearNode = newNode;
        }

        public char Dequeue()
        {
            // Queue is empty, return the "null character"
            if (IsEmpty())
            {
                return '\0';
            }

            char removedCharacter = frontNode.Data;
            frontNode = frontNode.Next;

            // If the queue became empty, rear must also be reset
            if (frontNode == null)
            {
                rearNode = null;
            }

            return removedCharacter;
        }

        public bool IsEmpty()
        {
            return frontNode == null;
        }
    }

    // ------------------------------------------------------------
    // TASK B: Dynamic Stack (linked list) + Static Queue (array)
    // ------------------------------------------------------------

    // One node of the dynamic stack (linked list element)
    class StackNode
    {
        public char Data;
        public StackNode Next;

        public StackNode(char character)
        {
            Data = character;
            Next = null;
        }
    }

    // Dynamic stack: uses linked list nodes
    class DynamicStack
    {
        private StackNode topNode;

        public DynamicStack()
        {
            topNode = null;
        }

        public void Push(char character)
        {
            StackNode newNode = new StackNode(character);
            newNode.Next = topNode; // new node points to the old top
            topNode = newNode;      // new node becomes the top
        }

        public char Pop()
        {
            // Stack is empty, return the "null character"
            if (IsEmpty())
            {
                return '\0';
            }

            char removedCharacter = topNode.Data;
            topNode = topNode.Next;
            return removedCharacter;
        }

        public bool IsEmpty()
        {
            return topNode == null;
        }
    }

    // Static queue: circular array with a fixed size
    class StaticQueue
    {
        private const int MaxSize = 100;
        private char[] queueData;
        private int frontIndex;
        private int rearIndex;
        private int elementCount;

        public StaticQueue()
        {
            queueData = new char[MaxSize];
            frontIndex = 0;
            rearIndex = 0;
            elementCount = 0;
        }

        public bool Enqueue(char character)
        {
            // Queue is full
            if (elementCount >= MaxSize)
            {
                return false;
            }

            queueData[rearIndex] = character;
            rearIndex = (rearIndex + 1) % MaxSize; // wrap around at the end of the array
            elementCount = elementCount + 1;
            return true;
        }

        public char Dequeue()
        {
            // Queue is empty, return the "null character"
            if (IsEmpty())
            {
                return '\0';
            }

            char removedCharacter = queueData[frontIndex];
            frontIndex = (frontIndex + 1) % MaxSize; // wrap around at the end of the array
            elementCount = elementCount - 1;
            return removedCharacter;
        }

        public bool IsEmpty()
        {
            return elementCount == 0;
        }
    }

    // ------------------------------------------------------------
    // Main program
    // ------------------------------------------------------------
    class Program
    {
        // Helper: returns true if the character is a letter or a digit
        static bool IsAlphaNumeric(char character)
        {
            bool isLowerLetter = character >= 'a' && character <= 'z';
            bool isUpperLetter = character >= 'A' && character <= 'Z';
            bool isDigit = character >= '0' && character <= '9';

            return isLowerLetter || isUpperLetter || isDigit;
        }

        // Helper: converts an uppercase letter to lowercase
        static char ToLowerCharacter(char character)
        {
            if (character >= 'A' && character <= 'Z')
            {
                return (char)(character + ('a' - 'A'));
            }

            return character;
        }

        static void Main(string[] args)
        {
            // Step 1: read the input
            Console.Write("Adj meg egy szot / mondatot: ");
            string inputText = Console.ReadLine();

            if (inputText == null)
            {
                return;
            }

            // Step 2: start the time measurement
            Stopwatch stopwatch = new Stopwatch();
            stopwatch.Start();

            // Step 3: create the data structures
            StaticStack stackA = new StaticStack();
            DynamicQueue queueA = new DynamicQueue();

            DynamicStack stackB = new DynamicStack();
            StaticQueue queueB = new StaticQueue();

            // Step 4: go through the text and fill the structures
            // (only letters and digits, converted to lowercase)
            int cleanLength = 0;
            for (int index = 0; index < inputText.Length; index++)
            {
                char currentCharacter = inputText[index];

                if (IsAlphaNumeric(currentCharacter))
                {
                    char cleanCharacter = ToLowerCharacter(currentCharacter);
                    cleanLength = cleanLength + 1;

                    // Fill case A
                    stackA.Push(cleanCharacter);
                    queueA.Enqueue(cleanCharacter);

                    // Fill case B
                    stackB.Push(cleanCharacter);
                    queueB.Enqueue(cleanCharacter);
                }
            }

            // Step 5: check case A (static stack + dynamic queue)
            int loopCountA = 0;
            bool isPalindromeA = true;
            while (!stackA.IsEmpty() && !queueA.IsEmpty())
            {
                loopCountA = loopCountA + 1;

                char charFromStackA = stackA.Pop();
                char charFromQueueA = queueA.Dequeue();

                if (charFromStackA != charFromQueueA)
                {
                    isPalindromeA = false;
                    break;
                }
            }

            // Step 6: check case B (dynamic stack + static queue)
            int loopCountB = 0;
            bool isPalindromeB = true;
            while (!stackB.IsEmpty() && !queueB.IsEmpty())
            {
                loopCountB = loopCountB + 1;

                char charFromStackB = stackB.Pop();
                char charFromQueueB = queueB.Dequeue();

                if (charFromStackB != charFromQueueB)
                {
                    isPalindromeB = false;
                    break;
                }
            }

            // Step 7: stop the time measurement and convert ticks to microseconds
            stopwatch.Stop();
            double elapsedMicroseconds = stopwatch.ElapsedTicks * 1000000.0 / Stopwatch.Frequency;

            // Step 8: write the results
            Console.WriteLine();
            Console.WriteLine("--- Eredmenyek ---");

            string resultTextA;
            if (isPalindromeA)
            {
                resultTextA = "Palindrom!";
            }
            else
            {
                resultTextA = "Nem palindrom!";
            }

            string resultTextB;
            if (isPalindromeB)
            {
                resultTextB = "Palindrom!";
            }
            else
            {
                resultTextB = "Nem palindrom!";
            }

            Console.WriteLine("A) eset (Statikus Verem + Dinamikus Sor): " + resultTextA);
            Console.WriteLine("   - Elvegzett osszehasonlitasok szama (Ciklusok): " + loopCountA);

            Console.WriteLine("B) eset (Dinamikus Verem + Statikus Sor): " + resultTextB);
            Console.WriteLine("   - Elvegzett osszehasonlitasok szama (Ciklusok): " + loopCountB);

            Console.WriteLine();
            Console.WriteLine("--- Teljesitmeny es Bonyolultsag ---");
            Console.WriteLine("Mert futasi ido: " + elapsedMicroseconds.ToString("F2") + " mikroszekundum (us)");
            Console.WriteLine("Hasznalt konyvtarak: System, System.Diagnostics");
            Console.WriteLine("Elmeleti komplexitas:");
            Console.WriteLine("   - Idoigeny (Time Complexity): O(N) - ahol N a tiszta karakterek szama (linearis ellenorzes)");
            Console.WriteLine("   - Terigeny (Space Complexity): O(N) - a tarolt karakterek szama a veremben es sorban");

            // Step 9: keep the console window open
            Console.WriteLine();
            Console.Write("Nyomj meg egy gombot a kilepeshez...");
            Console.ReadKey();
        }
    }
}