
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace std;

// =====================================================
// KLASA QUEUE - kolejka FIFO
// =====================================================
class Queue {
    private:
        int* data;
        int capacity;
        int count;
        int firstElemIndex;
    
        // Enlarging array capacity
        void grow() {
            if(capacity > numeric_limits<int>::max() / 2){
                throw length_error("Nie mozna dalej powiekszyc kolejki.");
            }
            
            int newCapacity = capacity * 2;
    
            int* newData = new int[newCapacity];
    
            // Fill new enlarged array with values (FIFO)
            for(int i = 0; i < count; i++){
                newData[i] = data[(firstElemIndex + i) % capacity];
            }
    
            // Deleteing old array with its pointer
            delete[] data;
            data = nullptr;
    
            // Assign new enlarged array data
            data = newData;
            newData = nullptr;
            capacity = newCapacity;
            firstElemIndex = 0;
    
            cout << "\n# Tablica zostala powiekszona do " << capacity << " elementow.\n";
        }
    
    public:
        // Constructor
        Queue(int initialCapacity = 4) {
            if(initialCapacity <= 0){
                throw invalid_argument("Niepoprawna pojemnosc kolejki.");
            }
            
            data = nullptr;
            capacity = 0;
            count = 0;
            firstElemIndex = 0;
            
            data = new int[initialCapacity];
            capacity = initialCapacity;
        }
        
        // Destructor 
        ~Queue() {
            delete[] data;
            data = nullptr;
        }
        
        // Adding new element to Queue
        void enqueue(int value) {
            // Enlarge array if is full
            if(count == capacity) grow();
            
            // Get last added element index in Queue
            int lastElemIndex = (firstElemIndex + count) % capacity;
            
            data[lastElemIndex] = value;
            count++;
            
            cout << "# Dodano element: " << value << "\n";
        }
        
        // Pop first element from Queue
        bool dequeue(int& removedValue) {
            if(isEmpty()) return false;
            
            removedValue = data[firstElemIndex];
            
            firstElemIndex = (firstElemIndex + 1) % capacity;
            count--;
            
            // Queue emptied - reset firstElemIndex to 0
            if(count == 0) firstElemIndex = 0;
            
            return true;
        }
        
        // Getter for first element in Queue
        bool front(int& firstValue) const {
            if(isEmpty()) return false;
            
            firstValue = data[firstElemIndex];
            
            return true;
        }
        
        bool isEmpty() const {
            return count == 0;
        }
        
        int size() const {
            return count;
        }
        
        int getCapacity() const {
            return capacity;
        }
        
        // Returns pointer to existing Queue array
        const int* getData() const {
            return data;
        }
        
        // Returns index of first Queue element
        int getFirstElemIndex() const {
            return firstElemIndex;
        }
        
        // Printing out the entire queue
        void print() const {
            if(isEmpty()){
                cout << "\tKolejka jest pusta.\n";
                return;
            }
            
            cout << "\tElementy kolejki: ";
            
            for (int i = 0; i < count; i++) {
                cout << data[(firstElemIndex + i) % capacity] << " ";
            }
            
            cout << "\n";
        }
        
        // Copy constructor
        Queue(const Queue& other) {
            data = nullptr;
            
            capacity = other.capacity;
            count = other.count;
            firstElemIndex = 0;
            
            data = new int[capacity];
            
            for (int i = 0; i < count; i++) {
                data[i] = other.data[(other.firstElemIndex + i) % other.capacity];
            }
        }
        
        // Copy assignment operator
        Queue& operator=(const Queue& other) {
            // Check if assigning Queue to itself
            if(this == &other) return *this;
            
            // Create new array
            int* newData = new int[other.capacity];
            
            // Copy elements in FIFO order
            for (int i = 0; i < other.count; i++) {
                newData[i] = other.data[(other.firstElemIndex + i) % other.capacity];
            }
            
            // Delete old array
            delete[] data;
            data = nullptr;
            
            // Assign new array
            data = newData;
            newData = nullptr;
            
            capacity = other.capacity;
            count = other.count;
            firstElemIndex = 0;
            
            return *this;
        }
};

// =====================================================
//              RECURRENCE - SUM QUEUE ELEMENTS
// =====================================================
long long recursiveSum(const int* array, int length, int& calls, int firstElemIndex, int capacity, int index = 0){
    // Counting function calls
    calls++;

    // Stop condition
    if (array == nullptr || index >= length || capacity <= 0) {
        return 0;
    }

    // Get actual index in circular Queue array
    int currentIndex = (firstElemIndex + index) % capacity;

    // Sum current element and call function recursively
    return array[currentIndex] + recursiveSum(array, length, calls, firstElemIndex, capacity, index + 1);
}

// =====================================================
//              PASSING BY VALUE
// =====================================================
void demonstrateByValue(Queue queue) {
    cout << "\n--- TEST PRZEKAZANIA PRZEZ WARTOSC ---";
    cout << "\n *      Usuwamy pierwszy element     * \n";

    int removedValue;

    if(queue.dequeue(removedValue)){
        cout << "# Usunieto z kopii: " << removedValue << "\n";
        
    } else {
        cout << "# Kolejka jest pusta.\n";
    }

    cout << "# Kopia po usunieciu:\n";
    queue.print();
}

// =====================================================
//              PASSING BY REFERENCE
// =====================================================
void demonstrateByReference(Queue& queue) {
    cout << "\n--- TEST PRZEKAZANIA PRZEZ REFERENCJE ---";
    cout << "\n *      Usuwamy pierwszy element     * \n";

    int removedValue;

    if (queue.dequeue(removedValue)) {
        cout << "# Usunieto z oryginalnej kolejki: " << removedValue << "\n";
        
    } else {
        cout << "Kolejka jest pusta.\n";
        
    }
}

// =====================================================
//                  NUMBERS PROVIDING
// =====================================================
bool readInt(const string& message, int& value) {
    while(true){
        cout << message;
        
        if(cin >> value) return true;
        
        if(cin.eof()) return false;
        
        cout << "Blad! Wprowadz poprawna liczbe.\n";
        
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// =====================================================
//                      MENU
// =====================================================
void showMenu() {
    cout << "\n====================================\n";
    cout << "             KOLEJKA FIFO\n";
    cout << "====================================\n";

    cout << "1. Dodaj element (enqueue)\n";
    cout << "2. Usun element (dequeue)\n";
    cout << "3. Pokaz pierwszy element (front)\n";
    cout << "4. Wypisz cala kolejke\n";
    cout << "5. Pokaz rozmiar i pojemnosc\n";
    cout << "6. Oblicz rekurencyjna sume tablicy\n";
    cout << "7. Test przekazania przez wartosc\n";
    cout << "8. Test przekazania przez referencje\n";
    cout << "0. Wyjscie\n";

    cout << "====================================\n";
}

// =====================================================
//                      MAIN
// =====================================================
int main() {
    Queue queue(4);
    bool running = true;

    while(running){
        showMenu();
        
        int option;
        
        if(!readInt("Wybierz opcje: ", option)){
            break;
        }
        
        switch(option){
            case 1: { // Add element
                int value;
                
                if (!readInt("# Podaj wartosc: ", value)) {
                    return 0;
                }
                
                queue.enqueue(value);
                
                cout << "# Liczba elementow: " << queue.size() << "\n";
                cout << "# Pojemnosc tablicy: " << queue.getCapacity() << "\n";
                
                break;
            }
            case 2: { // Dequeue element
                int removedValue;
                
                if(queue.dequeue(removedValue)){
                    cout << "# Usunieto element: " << removedValue << "\n";
                    
                } else {
                    cout << "# Kolejka jest pusta!\n";
                }
                
                break;
            }
            case 3: { // Display first element
                int firstValue;
                
                if(queue.front(firstValue)){
                    cout << "# Pierwszy element: " << firstValue << "\n";
                    
                }
                else {
                    cout << "# Kolejka jest pusta!\n";
                }
                
                break;
            }
            case 4: { // Print out the Queue elements
                queue.print();
                
                break;
            }
            case 5: { // Display size, capacity and isEmpty from the Queue
                cout << "# Liczba elementow: " << queue.size() << "\n";
                cout << "# Pojemnosc tablicy: " << queue.getCapacity() << "\n";
                cout << "# Kolejka jest pusta: ";
                
                if(queue.isEmpty()){
                    cout << "Tak\n";
                }
                else {
                    cout << "Nie\n";
                }
                
                break;
            }
            case 6: { // Recursive sum of Queue elements
                int calls = 0;
                
                long long sum = recursiveSum(
                    queue.getData(),
                    queue.size(),
                    calls,
                    queue.getFirstElemIndex(),
                    queue.getCapacity()
                );
                
                cout << "# Suma elementow kolejki: " << sum << "\n";
                cout << "# Liczba wywolan rekurencyjnych: " << calls << "\n";
                
                break;
            }
            case 7: { // Copying Queue
                
                cout << "\n# Oryginalna kolejka przed kopiowaniem:\n";
                queue.print();
                
                demonstrateByValue(queue);
                
                cout << "# Oryginalna kolejka po kopiowaniu:\n";
                queue.print();
                
                break;
            }
            case 8: { // Passing by reference
                
                cout << "\n# Oryginalna kolejka przed wywolaniem:\n";
                queue.print();
                
                demonstrateByReference(queue);
                
                cout << "# Oryginalna kolejka po wywolaniu:\n";
                queue.print();
                
                break;
            }
            case 0: { // Exit
                
                cout << "# Koniec programu.\n";
                running = false;
                
                break;
            }
            default: {
                cout << "# Niepoprawna opcja!\n";
                break;
            }
        }
    }

    return 0;
}