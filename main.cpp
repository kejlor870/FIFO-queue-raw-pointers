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
        int* data;       // Wskaznik do dynamicznej tablicy
        int capacity;    // Pojemnosc tablicy
        int count;       // Aktualna liczba elementow
        int head;        // Indeks pierwszego elementu kolejki
    
        // Powiekszanie tablicy
        void grow() {
            int newCapacity = capacity * 2;
    
            int* newData = new int[newCapacity];
    
            // Kopiowanie elementow w kolejnosci FIFO
            for (int i = 0; i < count; i++) {
                newData[i] = data[(head + i) % capacity];
            }
    
            // Usuwamy stara tablice
            delete[] data;
            data = nullptr;
    
            // Podmieniamy tablice
            data = newData;
            capacity = newCapacity;
            head = 0;
    
            cout << "Tablica zostala powiekszona do "
                 << capacity << " elementow.\n";
        }
    
    public:
    
        // Konstruktor
        Queue(int initialCapacity = 4) {
            data = nullptr;
            capacity = 0;
            count = 0;
            head = 0;
    
            if (initialCapacity <= 0) {
                throw invalid_argument("Niepoprawna pojemnosc kolejki.");
            }
    
            data = new int[initialCapacity];
            capacity = initialCapacity;
        }
    
        // Destruktor
        ~Queue() {
            delete[] data;
            data = nullptr;
        }
    
        // Dodawanie elementu do kolejki
        void enqueue(int value) {
    
            // Sprawdzamy, czy tablica jest pelna
            if (count == capacity) {
                grow();
            }
    
            // Obliczamy indeks konca kolejki
            int tail = (head + count) % capacity;
    
            data[tail] = value;
            count++;
    
            cout << "Dodano element: " << value << "\n";
        }
    
        // Usuwanie pierwszego elementu
        bool dequeue(int& removedValue) {
    
            if (isEmpty()) {
                return false;
            }
    
            removedValue = data[head];
    
            head = (head + 1) % capacity;
            count--;
    
            // Jezeli kolejka jest pusta, zerujemy poczatek
            if (count == 0) {
                head = 0;
            }
    
            return true;
        }
    
        // Odczyt pierwszego elementu bez usuwania
        bool front(int& firstValue) const {
    
            if (isEmpty()) {
                return false;
            }
    
            firstValue = data[head];
            return true;
        }
    
        // Sprawdzanie, czy kolejka jest pusta
        bool isEmpty() const {
            return count == 0;
        }
    
        // Zwracanie liczby elementow
        int size() const {
            return count;
        }
    
        // Zwracanie pojemnosci tablicy
        int getCapacity() const {
            return capacity;
        }
    
        // Wypisywanie calej kolejki
        void print() const {
    
            if (isEmpty()) {
                cout << "Kolejka jest pusta.\n";
                return;
            }
    
            cout << "Elementy kolejki: ";
    
            for (int i = 0; i < count; i++) {
                cout << data[(head + i) % capacity] << " ";
            }
    
            cout << "\n";
        }
    
        // Ręczne kopiowanie kolejki do aktualnego obiektu
        void copyFrom(const Queue& other) {
    
            // Zabezpieczenie przed kopiowaniem do samej siebie
            if (this == &other) {
                return;
            }
    
            int* newData = new int[other.capacity];
    
            // Przepisujemy elementy petla
            for (int i = 0; i < other.count; i++) {
                newData[i] = other.data[(other.head + i) % other.capacity];
            }
    
            // Usuwamy stara tablice
            delete[] data;
            data = nullptr;
    
            // Podmieniamy wskaznik
            data = newData;
    
            // Aktualizujemy informacje o kolejce
            capacity = other.capacity;
            count = other.count;
            head = 0;
        }
};


// =====================================================
// REKURENCJA - SUMOWANIE TABLICY
// =====================================================

int recursiveSum(const int* array, int length, int& calls, int index = 0) {

    // Zliczanie wywolan funkcji
    calls++;

    // Warunek stopu
    if (array == nullptr || index >= length) {
        return 0;
    }

    // Aktualny element + kolejne wywolanie funkcji
    return array[index] + recursiveSum(array, length, calls, index + 1);
}


// =====================================================
// PRZEKAZANIE PRZEZ WARTOSC - RECZNA KOPIA
// =====================================================

void demonstrateByValue(const Queue& original) {

    cout << "\n--- TEST KOPIOWANIA KOLEJKI ---\n";

    // Tworzymy nowa kolejke
    Queue copy(4);

    // Recznie kopiujemy elementy
    copy.copyFrom(original);

    int removedValue;

    if (copy.dequeue(removedValue)) {
        cout << "Usunieto z kopii: " << removedValue << "\n";
    }

    cout << "Kopia po usunieciu:\n";
    copy.print();

    cout << "Oryginalna kolejka:\n";
    original.print();
}


// =====================================================
// PRZEKAZANIE PRZEZ REFERENCJE
// =====================================================

void demonstrateByReference(Queue& queue) {

    cout << "\n--- TEST PRZEKAZANIA PRZEZ REFERENCJE ---\n";

    int removedValue;

    if (queue.dequeue(removedValue)) {
        cout << "Usunieto z oryginalnej kolejki: " << removedValue << "\n";
    }
    else {
        cout << "Kolejka jest pusta.\n";
    }
}


// =====================================================
// WCZYTYWANIE LICZB
// =====================================================

bool readInt(string message, int& value) {

    while (true) {

        cout << message;

        if (cin >> value) {
            return true;
        }

        if (cin.eof()) {
            return false;
        }

        cout << "Blad! Wprowadz poprawna liczbe.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


// =====================================================
// MENU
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
    cout << "7. Test recznego kopiowania kolejki\n";
    cout << "8. Test przekazania przez referencje\n";
    cout << "0. Wyjscie\n";

    cout << "====================================\n";
}


// =====================================================
// MAIN
// =====================================================

int main() {

    Queue queue(4);

    bool running = true;

    while (running) {

        showMenu();

        int option;

        if (!readInt("Wybierz opcje: ", option)) {
            break;
        }

        switch (option) {

        // Dodawanie elementu
        case 1: {

            int value;

            if (!readInt("Podaj wartosc: ", value)) {
                return 0;
            }

            queue.enqueue(value);

            cout << "Liczba elementow: " << queue.size() << "\n";
            cout << "Pojemnosc tablicy: "
                 << queue.getCapacity() << "\n";

            break;
        }

        // Usuwanie elementu
        case 2: {

            int removedValue;

            if (queue.dequeue(removedValue)) {
                cout << "Usunieto element: "
                     << removedValue << "\n";
            }
            else {
                cout << "Kolejka jest pusta!\n";
            }

            break;
        }

        // Podglad pierwszego elementu
        case 3: {

            int firstValue;

            if (queue.front(firstValue)) {
                cout << "Pierwszy element: "
                     << firstValue << "\n";
            }
            else {
                cout << "Kolejka jest pusta!\n";
            }

            break;
        }

        // Wypisywanie calej kolejki
        case 4:

            queue.print();
            break;

        // Rozmiar i pojemnosc
        case 5:

            cout << "Liczba elementow: "
                 << queue.size() << "\n";

            cout << "Pojemnosc tablicy: "
                 << queue.getCapacity() << "\n";

            cout << "Czy kolejka jest pusta? ";

            if (queue.isEmpty()) {
                cout << "Tak\n";
            }
            else {
                cout << "Nie\n";
            }

            break;

        // Rekurencyjne sumowanie tablicy
        case 6: {

            int length;

            if (!readInt("Podaj liczbe elementow (0-100): ", length)) {
                return 0;
            }

            if (length < 0 || length > 100) {
                cout << "Niepoprawna liczba elementow.\n";
                break;
            }

            int values[100];

            for (int i = 0; i < length; i++) {

                if (!readInt(
                    "Podaj element " + to_string(i + 1) + ": ",
                    values[i])) {
                    return 0;
                }
            }

            int calls = 0;

            int sum = recursiveSum(values, length, calls);

            cout << "Suma elementow: " << sum << "\n";
            cout << "Liczba wywolan rekurencyjnych: "
                 << calls << "\n";

            break;
        }

        // Reczne kopiowanie kolejki
        case 7:

            cout << "\nOryginalna kolejka przed kopiowaniem:\n";
            queue.print();

            demonstrateByValue(queue);

            cout << "Oryginalna kolejka po kopiowaniu:\n";
            queue.print();

            break;

        // Przekazanie przez referencje
        case 8:

            cout << "\nOryginalna kolejka przed wywolaniem:\n";
            queue.print();

            demonstrateByReference(queue);

            cout << "Oryginalna kolejka po wywolaniu:\n";
            queue.print();

            break;

        // Wyjscie
        case 0:

            cout << "Koniec programu.\n";
            running = false;
            break;

        default:

            cout << "Niepoprawna opcja!\n";
            break;
        }
    }

    return 0;
}
