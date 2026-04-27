#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/hello.hpp"
#include "../src/link.hpp"

TEST_CASE("Link stores and returns its material", "[Link]") {
    Link gold("Gold");
    REQUIRE(gold.get_material() == "Gold");
}

TEST_CASE("Link stores any string as material", "[Link]") {
    Link fancy("Vibranium");
    REQUIRE(fancy.get_material() == "Vibranium");
}

TEST_CASE("Node initialises with a Link and null next pointer", "[Node]") {
    Link silver("Silver");
    Node node(&silver);

    REQUIRE(node.link == &silver);
    REQUIRE(node.next == nullptr);
    REQUIRE(node.link->get_material() == "Silver");
}

TEST_CASE("Node can be manually chained to another Node", "[Node]") {
    Link a("Iron");
    Link b("Steel");
    Node first(&a);
    Node second(&b);

    first.next = &second;

    REQUIRE(first.next == &second);
    REQUIRE(first.next->link->get_material() == "Steel");
}


TEST_CASE("A new LinkedList is empty", "[LinkedList]") {
    LinkedList list;
    REQUIRE(list.is_empty() == true);
    REQUIRE(list.get_size() == 0);
    REQUIRE(list.get_head() == nullptr);
}

TEST_CASE("Appending one Link makes the list non-empty", "[LinkedList]") {
    LinkedList list;
    Link gold("Gold");
    list.append(&gold);

    REQUIRE(list.is_empty() == false);
    REQUIRE(list.get_size() == 1);
}

TEST_CASE("First appended Link becomes the HEAD", "[LinkedList]") {
    LinkedList list;
    Link gold("Gold");
    list.append(&gold);

    REQUIRE(list.get_head() != nullptr);
    REQUIRE(list.get_head()->link == &gold);
    REQUIRE(list.get_head()->next == nullptr);
}

TEST_CASE("Multiple appends maintain insertion order", "[LinkedList]") {
    LinkedList list;
    Link gold("Gold");
    Link silver("Silver");
    Link bronze("Bronze");

    list.append(&gold);
    list.append(&silver);
    list.append(&bronze);

    REQUIRE(list.get_size()         == 3);
    REQUIRE(list.get_material_at(0) == "Gold");
    REQUIRE(list.get_material_at(1) == "Silver");
    REQUIRE(list.get_material_at(2) == "Bronze");
}

TEST_CASE("HEAD next pointer links correctly through the chain", "[LinkedList]") {
    LinkedList list;
    Link a("A");
    Link b("B");
    Link c("C");

    list.append(&a);
    list.append(&b);
    list.append(&c);

    Node* head = list.get_head();
    REQUIRE(head->link->get_material()             == "A");
    REQUIRE(head->next->link->get_material()       == "B");
    REQUIRE(head->next->next->link->get_material() == "C");
    REQUIRE(head->next->next->next                 == nullptr);
}

TEST_CASE("Tail node's next pointer is always nullptr", "[LinkedList]") {
    LinkedList list;
    Link iron("Iron");
    Link steel("Steel");

    list.append(&iron);
    list.append(&steel);

    Node* current = list.get_head();
    while (current->next != nullptr) current = current->next;
    REQUIRE(current->next == nullptr);
}


TEST_CASE("get_material_at returns correct material for each valid index", "[LinkedList]") {
    LinkedList list;
    Link a("Copper");
    Link b("Tin");
    Link c("Zinc");
    list.append(&a);
    list.append(&b);
    list.append(&c);

    REQUIRE(list.get_material_at(0) == "Copper");
    REQUIRE(list.get_material_at(1) == "Tin");
    REQUIRE(list.get_material_at(2) == "Zinc");
}

TEST_CASE("get_material_at throws out_of_range for negative index", "[LinkedList]") {
    LinkedList list;
    Link gold("Gold");
    list.append(&gold);

    REQUIRE_THROWS_AS(list.get_material_at(-1), std::out_of_range);
}

TEST_CASE("get_material_at throws out_of_range for index >= size", "[LinkedList]") {
    LinkedList list;
    Link gold("Gold");
    list.append(&gold);

    REQUIRE_THROWS_AS(list.get_material_at(1),  std::out_of_range);
    REQUIRE_THROWS_AS(list.get_material_at(99), std::out_of_range);
}

TEST_CASE("get_material_at throws out_of_range on empty list", "[LinkedList]") {
    LinkedList list;
    REQUIRE_THROWS_AS(list.get_material_at(0), std::out_of_range);
}