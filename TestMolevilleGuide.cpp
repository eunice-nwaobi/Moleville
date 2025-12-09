/*
 * Copyright Kardium Inc. 2024.
 */

#include <stdio.h>
#include "MoleGuide.cpp"
#include "munit.cpp"
#include <iostream>
#define INFINITY 2147483640

static void assertRoutesEqual(const char* message, const Route& expectedRoute, const Route& route) {
    bool success = mu_assert(message, Route_equals(expectedRoute, route));

    if (!success) {
        printf("Expected route:\n");
        Route_print(expectedRoute);

        printf("Actual route:\n");
        Route_print(route);
    }
}


static void test_a_to_b() {
    mu_startTest("a_to_b");
    Route expectedRoute = {2, 2, {{Entrance, North}, {Slide, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Entrance, Slide));
    mu_finishTest();
}

static void test_a_to_b_1(){
    mu_startTest("a_to_b_1");
    Route expectedRoute = {4, 5, {{Entrance, East}, {Community_Centre, West}, {Market, East}, {Public_Works, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Entrance, Public_Works));
    mu_finishTest();
}

//1
static void test_a_to_b_2(){
    mu_startTest("a_to_b_2");
    Route expectedRoute = {4, 10, {{Theatre, North}, {School, West}, {Slide, East}, {Entrance, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Theatre, Entrance));
    mu_finishTest();
}

//2
static void test_a_to_b_3(){
    mu_startTest("a_to_b_3");
    Route expectedRoute = {5, 11, {{Pool, South}, {Museum, East}, {Theatre, North}, {School, West}, {Slide, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Pool, Slide));
    mu_finishTest();
}

//3
static void test_a_to_b_4(){
    mu_startTest("a_to_b_4");
    Route expectedRoute = {3, 2, {{Public_Works, North}, {Community_Centre, West}, {Market, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Public_Works, Market));
    mu_finishTest();
}

//4
static void test_a_to_b_5(){
    mu_startTest("a_to_b_5");
    Route expectedRoute = {5, 8, {{Market, East}, {Public_Works, South}, {Theatre, North}, {School, South}, {Playground, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Market, Playground));
    mu_finishTest();
}

// //5
static void test_cave_no_1(){
    mu_startTest("cave_no");
    int ans = reportCaveIn(Market, South);
    mu_assert(CODELOC, ans==INFINITY);
    mu_finishTest();
}

// //6
static void test_cavefix_no_1(){
    mu_startTest("caveFIX_no");
    int ans = reportCaveInCleared(Market, South);
    mu_assert(CODELOC, ans==INFINITY);
    mu_finishTest();
}

//7
static void test_cave_tunnel_1(){
    mu_startTest("cave_repair_1");
    int ans = reportCaveIn(Playground, South); //  -> Community Centre
    Route expectedRoute = {0, -1, {}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Playground, Community_Centre));
    mu_finishTest();
}

//8
static void test_cave_repair_1(){
    mu_startTest("cave_repair_1");
    int ans = reportCaveIn(Slide, South); //  -> 1
    int ans2 = reportCaveInCleared(Slide, South); //  -> 2
    int ans3 = reportCaveInCleared(Slide, North); //  -> 2
    mu_assert(CODELOC, (ans&&ans2&&ans3)==0); // E, N, S for slide exist
    mu_finishTest();
}

//9
static void test_cave_tunnel_repair_1(){
    mu_startTest("cave_TUNNEL_repair_1");
    int ans = reportCaveIn(Slide, South); //  -> 1
    Route expectedRoute = {4, 6, {{Slide, East}, {Entrance, East}, {Community_Centre, West}, {Market, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Slide, Market));
    int ans2 = reportCaveInCleared(Slide, South); //  -> 2
    mu_assert(CODELOC, (ans&&ans2)==0);
    mu_finishTest();
}


// 10
static void test_cave_tunnel_repair_3(){
    mu_startTest("cave_TUNNEL_repair_3");
    int ans = reportCaveIn(Slide, South); //  -> 1
    int ans2 = reportCaveInCleared(Slide, South); //  -> 1
    Route expectedRoute = {3, 6, {{Slide, South}, {Pool, East}, {Market, FINISH}}};
    assertRoutesEqual(CODELOC, expectedRoute, findRoute(Slide, Market));
    mu_assert(CODELOC, (ans&&ans2)==0);
    mu_finishTest();
}

// 11
static void test_caveIn_1(){
    mu_startTest("cave_in");
    int ans = reportCaveIn(Slide, South);
    mu_assert(CODELOC, ans==0);
    mu_finishTest();
}

// end added 
int main() {
    mu_init("MolevilleGuide", initGuide, 0);
    test_a_to_b();
    test_a_to_b_1();     
    test_a_to_b_2();
    test_a_to_b_3();
    test_a_to_b_4();
    test_a_to_b_5();
    test_cave_no_1();
    test_cavefix_no_1();
    test_caveIn_1();
    test_cave_tunnel_1();
    test_cave_tunnel_repair_1();
    test_cave_tunnel_repair_3();
    test_cave_repair_1();
    
    return mu_summary();
}

