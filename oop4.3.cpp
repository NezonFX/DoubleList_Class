#include <iostream>
#include <clocale>
using namespace std;

template <typename T>
class DoublyLinkedList
{
private:
    struct Node
    {
        T data;
        Node *next;
        Node *prev;

        Node(const T &value)
        {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node *head;
    Node *tail;
    int count;

public:
    DoublyLinkedList();
    DoublyLinkedList(const T &firstElement);
    DoublyLinkedList(const DoublyLinkedList &other);
    DoublyLinkedList(DoublyLinkedList &&other) noexcept;

    ~DoublyLinkedList();

    DoublyLinkedList &operator=(const DoublyLinkedList &other);
    DoublyLinkedList &operator=(DoublyLinkedList &&other) noexcept;

    void initFirst(const T &value);
    void addElement(const T &value);
    bool removeElement(const T &key);
    Node *searchElement(const T &key) const;
    bool contains(const T &key) const;
    void printList() const;
    void printListReverse() const;
    void clearList();

    int getSize() const { return count; }
    bool isEmpty() const { return head == nullptr; }
    Node *getHead() const { return head; }
    Node *getTail() const { return tail; }
};

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(const T &firstElement)
{
    head = new Node(firstElement);
    tail = head;
    count = 1;
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(const DoublyLinkedList &other)
{
    head = nullptr;
    tail = nullptr;
    count = 0;

    Node *current = other.head;
    while (current != nullptr)
    {
        addElement(current->data);
        current = current->next;
    }
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(DoublyLinkedList &&other) noexcept
{
    head = other.head;
    tail = other.tail;
    count = other.count;

    other.head = nullptr;
    other.tail = nullptr;
    other.count = 0;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    clearList();
}

template <typename T>
DoublyLinkedList<T> &DoublyLinkedList<T>::operator=(const DoublyLinkedList &other)
{
    if (this != &other)
    {
        clearList();

        Node *current = other.head;
        while (current != nullptr)
        {
            addElement(current->data);
            current = current->next;
        }
    }
    return *this;
}

template <typename T>
DoublyLinkedList<T> &DoublyLinkedList<T>::operator=(DoublyLinkedList &&other) noexcept
{
    if (this != &other)
    {
        clearList();

        head = other.head;
        tail = other.tail;
        count = other.count;

        other.head = nullptr;
        other.tail = nullptr;
        other.count = 0;
    }
    return *this;
}

template <typename T>
void DoublyLinkedList<T>::initFirst(const T &value)
{
    clearList();
    head = new Node(value);
    tail = head;
    count = 1;
    cout << "Первый элемент инициализирован: " << head->data << endl;
}

template <typename T>
void DoublyLinkedList<T>::addElement(const T &value)
{
    Node *newNode = new Node(value);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count++;
}

template <typename T>
bool DoublyLinkedList<T>::removeElement(const T &key)
{
    if (head == nullptr)
        return false;

    Node *current = searchElement(key);

    if (current == nullptr)
        return false;

    if (current == head)
    {
        head = head->next;
        if (head != nullptr)
            head->prev = nullptr;
        else
            tail = nullptr;
    }

    else if (current == tail)
    {
        tail = tail->prev;
        if (tail != nullptr)
            tail->next = nullptr;
        else
            head = nullptr;
    }

    else
    {
        current->prev->next = current->next;
        current->next->prev = current->prev;
    }

    delete current;
    count--;
    return true;
}

template <typename T>
typename DoublyLinkedList<T>::Node *DoublyLinkedList<T>::searchElement(const T &key) const
{
    Node *current = head;
    while (current != nullptr)
    {
        if (current->data == key)
            return current;
        current = current->next;
    }
    return nullptr;
}

template <typename T>
bool DoublyLinkedList<T>::contains(const T &key) const
{
    return searchElement(key) != nullptr;
}

template <typename T>
void DoublyLinkedList<T>::printList() const
{
    if (head == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    Node *current = head;
    int index = 1;
    cout << "Элементы списка (" << count << "):" << endl;
    cout << "Прямой порядок: ";
    while (current != nullptr)
    {
        cout << current->data;
        if (current->next != nullptr)
            cout << " <-> ";
        current = current->next;
    }
    cout << endl;
}

template <typename T>
void DoublyLinkedList<T>::printListReverse() const
{
    if (tail == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    Node *current = tail;
    cout << "Обратный порядок: ";
    while (current != nullptr)
    {
        cout << current->data;
        if (current->prev != nullptr)
            cout << " <-> ";
        current = current->prev;
    }
    cout << endl;
}

template <typename T>
void DoublyLinkedList<T>::clearList()
{
    Node *current = head;
    while (current != nullptr)
    {
        Node *temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
T findMinSymmetricSum(DoublyLinkedList<T> &list)
{
    if (list.isEmpty())
    {
        cout << "Список пуст!" << endl;
        return 0;
    }

    auto *left = list.getHead();
    auto *right = list.getTail();

    T minSum = left->data + right->data;

    cout << "\nВычисление сумм симметричных элементов:" << endl;

    while (left != right && left->prev != right)
    {
        T sum = left->data + right->data;
        cout << left->data << " + " << right->data << " = " << sum << endl;

        if (sum < minSum)
            minSum = sum;

        left = left->next;
        right = right->prev;
    }

    if (left == right)
    {
        T sum = left->data + left->data;
        cout << left->data << " + " << left->data << " = " << sum << " (центральный)" << endl;
        if (sum < minSum)
            minSum = sum;
    }

    return minSum;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "--- Демонстрация с типом int ---" << endl;
    DoublyLinkedList<int> intList;
    intList.initFirst(10);
    intList.addElement(20);
    intList.addElement(30);
    intList.addElement(40);
    intList.addElement(50);

    intList.printList();
    intList.printListReverse();

    cout << "\nПоиск элемента 30: " << (intList.contains(30) ? "найден" : "не найден") << endl;
    cout << "Поиск элемента 100: " << (intList.contains(100) ? "найден" : "не найден") << endl;

    intList.removeElement(30);
    cout << "\nПосле удаления элемента 30:" << endl;
    intList.printList();

    DoublyLinkedList<int> copiedList(intList);
    cout << "\nКопия списка:" << endl;
    copiedList.printList();

    DoublyLinkedList<int> movedList(copiedList);
    cout << "\nПеремещенный список:" << endl;
    movedList.printList();
    cout << "Исходный список после перемещения: ";
    copiedList.printList();

    cout << "\n Демонстрация с типом string " << endl;
    DoublyLinkedList<string> stringList;
    stringList.addElement("Первый");
    stringList.addElement("Второй");
    stringList.addElement("Третий");
    stringList.printList();

    cout << "\n Задание 2.6 " << endl;

    const int n = 4;
    const int size = 2 * n;
    double arr[size] = {1.5, 3.2, 5.7, 2.1, 8.4, 6.3, 4.8, 7.9};

    cout << "\nИсходный массив: ";
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;

    DoublyLinkedList<double> doubleList;

    for (int i = 0; i < size; i++)
        doubleList.addElement(arr[i]);

    cout << "\nДвусвязный список:" << endl;
    doubleList.printList();
    doubleList.printListReverse();

    double result = findMinSymmetricSum(doubleList);

    cout << "\nРезультат (минимальная сумма симметричных элементов): " << result << endl;

    doubleList.clearList();
    cout << "\nПосле очистки списка: ";
    doubleList.printList();

    return 0;
}