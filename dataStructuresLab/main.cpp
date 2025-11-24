//
//  main.cpp
//  dataStructuresLab
//
//  Created by Gabriela Avila on 11/23/25.
//

#include <iostream>
#include <memory>
#include <utility>

using namespace std;

template <class T>
class queueC {
private:
    struct node {
        T elem;
        unique_ptr<node> next;

        node(T _elem, unique_ptr<node> _next = nullptr)
        {
            elem = _elem;
            next = move(_next);
        }
        

        ~node() {
            cout << "Destroyed: " << elem << endl;
        }
    };

    unique_ptr<node> head;
    node* tail = nullptr;

public:

    void push(T elem) {
        unique_ptr<node> new_node = make_unique<node>(elem);

        if (!head) {              // empty queue
            head = move(new_node);
            tail = head.get();
        } else {                  // append to end
            tail->next = move(new_node);
            tail = tail->next.get();
        }
    }

    T pop() {
        if (!head) throw runtime_error("Queue empty");

        T result = head->elem;
        head = move(head->next);

        if (!head) tail = nullptr;

        return result;
    }

    bool isEmpty() {
        return !head;
    }
};

template <class T>
class quack {
private:
    struct node {
        T elem;
        unique_ptr<node> next;

        node(T _elem, unique_ptr<node> _next = nullptr) {
            elem = _elem;
            next = move(_next);
        }

        ~node() {
            cout << "Destroyed: " << elem << endl;
        }
    };

    unique_ptr<node> head;
    node* tail = nullptr;

public:

    quack() {
        head = nullptr;
        tail = nullptr;
    }
    
    void push_back(T elem) {
            auto new_node = make_unique<node>(elem);

            if (!head) {
                head = move(new_node);
                tail = head.get();
                return;
            }

            tail->next = move(new_node);
            tail = tail->next.get();
        }
    
    void push_front(T elem) {
           auto new_node = make_unique<node>(elem, move(head));
           head = move(new_node);

           if (!tail)
           {
               tail = head.get();
           }
       }

    T pop_front() {
        T result = head->elem;
        head = move(head->next);
        return result;
    }
    
    T pop_back() {
            if (!head)
            {
                throw runtime_error("Queue empty");
            }

            if (head.get() == tail) {
                T result = head->elem;
                head.reset();
                tail = nullptr;
                return result;
            }

            node* prev = head.get();
            while (prev->next.get() != tail) {
                prev = prev->next.get();
            }

            T result = tail->elem;

            prev->next.reset();
            tail = prev;

            return result;
        }

    bool isEmpty() {
        return !head;
    }

};

int main() {
    queueC<int> q;

    q.push(10);
    q.push(11);
    q.push(12);

    cout << "POP: " << q.pop() << endl;
    
    
    quack<int> q1;
    
    q1.push_back(0);
    q1.push_back(1);
    q1.push_back(3);
    q1.push_front(4);
    q1.push_front(5);
    
    cout << "POP:" << q1.pop_back() << endl;
    cout << "POP:" << q1.pop_front() << endl;
}
