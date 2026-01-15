/// @file tests.cpp
/// @author 
/// @date October 20, 2023

/// 
/// TODO Update the file header with the appropriate information.
///

/// Provided testing file to implement framework based tests in. The examples
/// below demonstrates a basic empty test in each framework with a single
/// assertion. The version uses the supplied catch.hpp file in starter code.
///
/// Assignment details and provided code are created and
/// owned by Adam T Koehler, PhD - Copyright 2023.
/// University of Illinois Chicago - CS 251 Fall 2023

// Catch 2.x - Single Include Framework Testing
#define CATCH_CONFIG_MAIN

#include "prqueue.h"
#include "catch.hpp"

using namespace std;

// This is a basic test case example with sections.
// Requires: <no oter functions>
TEST_CASE("Test 0: The Null Test"){
    // In this section we test Scenario 1.
    SECTION("Test 0: Empty Truths"){
        REQUIRE(true == true);
    }

    // In this section we test Scenario 2.
    SECTION("Test 0: Empty Falsehoods"){
        REQUIRE(false == false);
    }
    
}

TEST_CASE("Test 1: Default Constructor True"){
    prqueue<int> defaultQueue;
    SECTION("SZ True"){
        REQUIRE(defaultQueue.size() == 0);
    }
    SECTION("Root True"){
        REQUIRE(defaultQueue.getRoot() == nullptr);
    }
}

TEST_CASE("Test 2: Default Constructor False"){
    prqueue<int> defaultQueue;
    SECTION("SZ False"){
        REQUIRE(defaultQueue.size() != 10);
    }
    SECTION("Root False"){
        REQUIRE(defaultQueue.getRoot() != &defaultQueue);
    }
}

TEST_CASE("Test 3: Enqueue "){
    prqueue<int> enQueue;
    enQueue.enqueue(89, 3);
    SECTION("SZ True"){
        REQUIRE(enQueue.size() == 1);
    }
    enQueue.enqueue(60, 1);
    SECTION("Two Nodes"){
        REQUIRE(enQueue.size() == 2);
    }
    prqueue<int> pq;

    SECTION("Peek on Empty Queue") {
        REQUIRE(pq.peek() == int()); 
    }

    SECTION("Peek Returns Highest Priority Element") {
        pq.enqueue(10, 5);
        pq.enqueue(20, 10);
        REQUIRE(pq.peek() == 20);
    }

    SECTION("Peek Does Not Remove Element") {
        pq.enqueue(30, 5);
        REQUIRE(pq.peek() == 30);
        REQUIRE(pq.peek() == 30);
        REQUIRE(pq.size() == 1);  
    }

    SECTION("Peek After Enqueueing Lower Priority") {
        pq.enqueue(40, 5);
        pq.enqueue(50, 4); 
        REQUIRE(pq.peek() == 40); 
    }

    SECTION("Peek After Enqueueing Higher Priority") {
        pq.enqueue(60, 5);
        pq.enqueue(70, 6); 
        REQUIRE(pq.peek() == 70); 
    }

    SECTION("Peek Maintains Order For Same Priority") {
        pq.enqueue(80, 7);
        pq.enqueue(90, 7); 
        REQUIRE(pq.peek() == 80); 
    }

    SECTION("Peek on Queue With Multiple Elements") {
        pq.enqueue(100, 5);
        pq.enqueue(110, 10);
        pq.enqueue(120, 1);
        REQUIRE(pq.peek() == 110); 
        pq.dequeue(); 
        REQUIRE(pq.peek() == 100); 
    }
}

TEST_CASE("TEST 3.5Priority Queue Enqueue Operations") {
    prqueue<int> pq;

    SECTION("Enqueue on empty queue") {
        pq.enqueue(10, 1);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with lowest priority") {
        pq.enqueue(20, 1);
        pq.enqueue(30, 0);
        REQUIRE(pq.size() == 2);
    }

    SECTION("Enqueue with highest priority") {
        pq.enqueue(15, 1);
        pq.enqueue(25, 2);
        REQUIRE(pq.size() == 2);
    }

    SECTION("Enqueue with medium priority") {
        pq.enqueue(40, 5);
        pq.enqueue(50, 5);
        pq.enqueue(60, 6);
        REQUIRE(pq.size() == 3);
    }

    SECTION("Enqueue multiple items with same priority") {
        pq.enqueue(35, 3);
        pq.enqueue(45, 3);
        REQUIRE(pq.size() == 2);
    }

    SECTION("Enqueue causing reordering") {
        pq.enqueue(55, 4);
        pq.enqueue(65, 4);
        pq.enqueue(75, 5);
        REQUIRE(pq.size() == 3);
    }

    SECTION("Enqueue with negative priority") {
        pq.enqueue(85, -1);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with zero priority") {
        pq.enqueue(95, 0);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with large priority number") {
        pq.enqueue(105, 999);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with large negative priority number") {
        pq.enqueue(115, -999);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with positive overflow priority") {
        pq.enqueue(125, INT_MAX);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with negative overflow priority") {
        pq.enqueue(135, INT_MIN);
        REQUIRE(pq.size() == 1);
    }

    SECTION("Enqueue with increasing priorities") {
        pq.enqueue(145, 1);
        pq.enqueue(155, 2);
        pq.enqueue(165, 3);
        REQUIRE(pq.size() == 3);
    }

    SECTION("Enqueue with decreasing priorities") {
        pq.enqueue(175, 3);
        pq.enqueue(185, 2);
        pq.enqueue(195, 1);
        REQUIRE(pq.size() == 3);
    }

    SECTION("Enqueue with mixed priorities") {
        pq.enqueue(205, 10);
        pq.enqueue(215, 1);
        pq.enqueue(225, 5);
        REQUIRE(pq.size() == 3);
    }

    SECTION("Enqueue duplicates") {
        pq.enqueue(235, 5);
        pq.enqueue(235, 5);
        REQUIRE(pq.size() == 2);
    }

}

TEST_CASE("Test 4: To string"){
    SECTION("NO NODES IN TREE"){
        prqueue<string> test;
        REQUIRE(test.toString() == "");
    }

    SECTION("ONE NODE"){
        prqueue<string> test;
        test.enqueue("Item 1", 1);
        REQUIRE(test.toString() == "1 value: Item 1\n");
    }

    SECTION("TWO NODES UNIQUE"){
        prqueue<string> test;
        test.enqueue("Adam", 1);
        test.enqueue("Scott", 5);
        REQUIRE(test.toString() == "1 value: Adam\n5 value: Scott\n");
    }

    SECTION("TWO NODES DUPLICATE"){
        prqueue<string> test;
        test.enqueue("David", 1);
        test.enqueue("David", 1);
        REQUIRE(test.toString() == "1 value: David\n1 value: David\n");
    }
}

TEST_CASE("Test 5: CLEAR"){
    SECTION("NO NODES IN TREE"){
        prqueue<string> test;
        test.clear();
        REQUIRE(test.getRoot() == nullptr);
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }

    SECTION("ONE NODE"){
        prqueue<string> test;
        test.enqueue("Item 1", 1);
        test.clear();
        REQUIRE(test.getRoot() == nullptr);
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }

    SECTION("TWO NODES UNIQUE"){
        prqueue<string> test;
        test.enqueue("Adam", 1);
        test.enqueue("Scott", 5);
        test.clear();
        REQUIRE(test.getRoot() == nullptr);
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }

    SECTION("TWO NODES DUPLICATE"){
        prqueue<string> test;
        test.enqueue("David", 1);
        test.enqueue("David", 1);
        test.clear();
        REQUIRE(test.getRoot() == nullptr);
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }
    SECTION("FOUR NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        test.enqueue(9, 3);
        test.enqueue(5, 8);
        test.clear();
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }

    SECTION("EIGHT NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        test.enqueue(9, 3);
        test.enqueue(5, 8);
        test.enqueue(6, 9);
        test.enqueue(8, 4);
        test.enqueue(82, 2);
        test.enqueue(93, 11);
        test.clear();
        REQUIRE(test.size() == 0);
        REQUIRE(test.toString() == "");
    }
}

TEST_CASE("Test 6: ="){
    SECTION("NO NODES IN TREE"){
        prqueue<int> test;
        prqueue<int> test2;
        test = test2;
        REQUIRE(test.size() == test2.size());
    }
    SECTION("TWO NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        prqueue<int> test2;
        test2 = test;
        REQUIRE(test.size() == test2.size());
        REQUIRE(test.toString() == test2.toString());
    }
    SECTION("TWO DUPLICATES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(4, 5);
        prqueue<int> test2;
        test2 = test;
        REQUIRE(test.size() == test2.size());
        REQUIRE(test.toString() == test2.toString());
    }
    SECTION("FOUR NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        test.enqueue(9, 3);
        test.enqueue(5, 8);
        prqueue<int> test2;
        test2 = test;
        REQUIRE(test.size() == test2.size());
        REQUIRE(test.toString() == test2.toString());
    }

    SECTION("SIX NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        test.enqueue(9, 3);
        test.enqueue(5, 8);
        test.enqueue(6, 9);
        test.enqueue(8, 4);
        prqueue<int> test2;
        test2 = test;
        REQUIRE(test.size() == test2.size());
        REQUIRE(test.toString() == test2.toString());
    }

    SECTION("EIGHT NODES"){
        prqueue<int> test;
        test.enqueue(4, 5);
        test.enqueue(8, 1);
        test.enqueue(9, 3);
        test.enqueue(5, 8);
        test.enqueue(6, 9);
        test.enqueue(8, 4);
        test.enqueue(82, 2);
        test.enqueue(93, 11);
        prqueue<int> test2;
        test2 = test;
        REQUIRE(test.size() == test2.size());
        REQUIRE(test.toString() == test2.toString());
    }
}

TEST_CASE("TEST 7: BEGIN AND NEXT"){
    prqueue<int> pq;

    SECTION("Dequeue from Empty Queue") {
        REQUIRE(pq.size() == 0);
        REQUIRE(pq.dequeue() == int()); 
    }

    SECTION("Dequeue Single Element") {
        pq.enqueue(10, 1);
        REQUIRE(pq.dequeue() == 10);
        REQUIRE(pq.size() == 0);
    }

    SECTION("Dequeue Maintains Order After Single Removal") {
        pq.enqueue(10, 1);
        pq.enqueue(20, 2);
        REQUIRE(pq.dequeue() == 10);
        REQUIRE(pq.dequeue() == 20);
        REQUIRE(pq.size() == 0);
    }

    SECTION("Dequeue All Elements") {
        pq.enqueue(30, 3);
        pq.enqueue(20, 2);
        pq.enqueue(10, 1);
        REQUIRE(pq.dequeue() == 10);
        REQUIRE(pq.dequeue() == 20);
        REQUIRE(pq.dequeue() == 30);
        REQUIRE(pq.size() == 0);
    }

    SECTION("Dequeue With Duplicate Priorities") {
        pq.enqueue(10, 2);
        pq.enqueue(20, 1);
        pq.enqueue(30, 1);
        REQUIRE(pq.dequeue() == 20); 
        REQUIRE(pq.dequeue() == 30);
        REQUIRE(pq.dequeue() == 10);
        REQUIRE(pq.size() == 0);
    }

    SECTION("Dequeue With Mixed Insertion Order") {
        pq.enqueue(30, 3);
        pq.enqueue(10, 1);
        pq.enqueue(40, 4);
        pq.enqueue(20, 2);
        REQUIRE(pq.dequeue() == 10);
        REQUIRE(pq.dequeue() == 20);
        REQUIRE(pq.dequeue() == 30);
        REQUIRE(pq.dequeue() == 40);
        REQUIRE(pq.size() == 0);
    }

    SECTION("Dequeue Until Empty and Attempt Dequeue Again") {
        pq.enqueue(1, 1);
        pq.enqueue(2, 2);
        pq.enqueue(3, 3);
        REQUIRE(pq.dequeue() == 1);
        REQUIRE(pq.dequeue() == 2);
        REQUIRE(pq.dequeue() == 3);
        REQUIRE(pq.size() == 0);
        REQUIRE(pq.dequeue() == int()); 
    }
}

TEST_CASE("TEST 8: DEQUEUE"){
    prqueue<int> pq;

    SECTION("Begin on Empty Queue") {
        pq.begin();
        int value = 0;
        int priority = 0;
        REQUIRE_FALSE(pq.next(value, priority));
    }

    SECTION("Single Element Queue") {
        pq.enqueue(10, 5);
        pq.begin();
        int value;
        int priority;
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 10);
        REQUIRE(priority == 5);
        REQUIRE_FALSE(pq.next(value, priority)); 
    }

    SECTION("Multiple Elements Queue") {
        pq.enqueue(10, 5);
        pq.enqueue(20, 3);
        pq.enqueue(30, 7);
        pq.begin();
        int value;
        int priority;
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 20);
        REQUIRE(priority == 3);
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 10);
        REQUIRE(priority == 5);
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 30);
        REQUIRE(priority == 7);
        REQUIRE_FALSE(pq.next(value, priority)); 
    }

    SECTION("Handle Duplicate Priorities") {
        pq.enqueue(10, 5);
        pq.enqueue(15, 5);
        pq.enqueue(20, 5);
        pq.begin();
        int value;
        int priority;
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 10);
        REQUIRE(priority == 5);
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 15);
        REQUIRE(priority == 5);
        REQUIRE(pq.next(value, priority));
        REQUIRE(value == 20);
        REQUIRE(priority == 5);
        REQUIRE_FALSE(pq.next(value, priority)); 
    }
}

TEST_CASE("TEST 9: PEEK") {
    prqueue<int> pq;

    SECTION("Peek on Empty Queue") {
        REQUIRE(pq.peek() == int()); 
    }

    SECTION("Peek Returns Highest Priority Element") {
        pq.enqueue(10, 5);
        pq.enqueue(20, 10);
        REQUIRE(pq.peek() == 20);
    }

    SECTION("Peek Does Not Remove Element") {
        pq.enqueue(30, 5);
        REQUIRE(pq.peek() == 30);
        REQUIRE(pq.peek() == 30);
        REQUIRE(pq.size() == 1);  
    }

    SECTION("Peek After Enqueueing Lower Priority") {
        pq.enqueue(40, 5);
        pq.enqueue(50, 4); 
        REQUIRE(pq.peek() == 40); 
    }

    SECTION("Peek After Enqueueing Higher Priority") {
        pq.enqueue(60, 5);
        pq.enqueue(70, 6); 
        REQUIRE(pq.peek() == 70); 
    }

    SECTION("Peek Maintains Order For Same Priority") {
        pq.enqueue(80, 7);
        pq.enqueue(90, 7);
        REQUIRE(pq.peek() == 80); 
    }

    SECTION("Peek on Queue With Multiple Elements") {
        pq.enqueue(100, 5);
        pq.enqueue(110, 10);
        pq.enqueue(120, 1);
        REQUIRE(pq.peek() == 110); 
        pq.dequeue(); 
        REQUIRE(pq.peek() == 100); 
    }
}

TEST_CASE("TEST 10: ==") {
    prqueue<int> pq1;
    prqueue<int> pq2;

    SECTION("Compare Two Empty Queues") {
        REQUIRE(pq1 == pq2); 
    }

    SECTION("Compare Queue With Itself") {
        pq1.enqueue(10, 1);
        REQUIRE(pq1 == pq1); 
    }

    SECTION("Compare Queues With Same Elements") {
        pq1.enqueue(10, 1);
        pq1.enqueue(20, 2);
        pq2.enqueue(10, 1);
        pq2.enqueue(20, 2);
        REQUIRE(pq1 == pq2); 

        pq2.enqueue(30, 3);
        REQUIRE_FALSE(pq1 == pq2); 
    }

    SECTION("Compare Queues With Same Elements in Different Order") {
        pq1.enqueue(10, 1);
        pq1.enqueue(20, 2);
        pq2.enqueue(20, 2);
        pq2.enqueue(10, 1);
        REQUIRE(pq1 == pq2); 
        
    }

    SECTION("Compare Queues With Different Elements") {
        pq1.enqueue(10, 1);
        pq2.enqueue(20, 1);
        REQUIRE_FALSE(pq1 == pq2); 

    SECTION("Compare Queues With Same Priorities But Different Values") {
        pq1.enqueue(10, 1);
        pq2.enqueue(10, 2);
        REQUIRE_FALSE(pq1 == pq2); 
    }

    SECTION("Compare Queues After Dequeueing") {
        pq1.enqueue(10, 1);
        pq1.enqueue(20, 2);
        pq2.enqueue(10, 1);
        pq2.enqueue(20, 2);
        
        pq1.dequeue(); 
        pq2.dequeue(); 
        REQUIRE(pq1 == pq2); 
        pq2.dequeue(); 
        REQUIRE_FALSE(pq1 == pq2); 
    }
}
}

