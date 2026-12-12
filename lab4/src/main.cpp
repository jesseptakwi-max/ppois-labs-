#include "graph/orthogonal_graph.hpp"
#include "sorting/bozo_sort.hpp"
#include "sorting/merge_sort.hpp"

#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace {

using Graph = ppois::graph::OrthogonalGraph<int>;

struct Student {
    std::string name;
    int grade;
};

bool read_integer(const std::string& prompt, int& value) {
    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            return true;
        }

        if (std::cin.eof()) {
            return false;
        }

        std::cout << "Invalid input. Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }
}

bool read_collection(std::vector<int>& values) {
    int count = 0;

    if (!read_integer("Number of elements (1-1000): ", count)) {
        return false;
    }

    while (count < 1 || count > 1000) {
        std::cout << "Please enter a number between 1 and 1000.\n";

        if (!read_integer("Number of elements: ", count)) {
            return false;
        }
    }

    values.clear();
    values.reserve(static_cast<std::size_t>(count));

    for (int index = 0; index < count; ++index) {
        int value = 0;

        if (!read_integer(
            "Element " + std::to_string(index + 1) + ": ",
            value
        )) {
            return false;
        }

        values.push_back(value);
    }

    return true;
}

void print_values(const std::vector<int>& values) {
    for (int value : values) {
        std::cout << value << ' ';
    }

    std::cout << '\n';
}

void demonstrate_merge_sort() {
    std::vector<int> values;

    if (!read_collection(values)) {
        return;
    }

    std::cout << "Before sorting: ";
    print_values(values);

    ppois::sorting::merge_sort(values);

    std::cout << "After Merge Sort: ";
    print_values(values);
}

void demonstrate_bozo_sort() {
    std::vector<int> values;

    if (!read_collection(values)) {
        return;
    }

    if (values.size() > 4) {
        std::cout << "Bozo Sort demonstration is limited to 4 elements "
                     "because of its extremely poor performance.\n";
        return;
    }

    std::cout << "Before sorting: ";
    print_values(values);

    std::mt19937 generator(std::random_device{}());

    try {
        const std::size_t attempts = ppois::sorting::bozo_sort(
            values,
            generator,
            1000000
        );

        std::cout << "After Bozo Sort: ";
        print_values(values);

        std::cout << "Attempts performed: " << attempts << '\n';
    } catch (const std::exception& error) {
        std::cout << "Sorting failed: " << error.what() << '\n';
    }
}

void demonstrate_student_sort() {
    int count = 0;

    if (!read_integer("Number of students (1-100): ", count)) {
        return;
    }

    while (count < 1 || count > 100) {
        std::cout << "Please enter a number between 1 and 100.\n";

        if (!read_integer("Number of students: ", count)) {
            return;
        }
    }

    std::vector<Student> students;
    students.reserve(static_cast<std::size_t>(count));

    for (int index = 0; index < count; ++index) {
        Student student;

        std::cout << "Student " << index + 1 << " name: ";

        if (!(std::cin >> student.name)) {
            return;
        }

        if (!read_integer("Grade (0-100): ", student.grade)) {
            return;
        }

        while (student.grade < 0 || student.grade > 100) {
            std::cout << "Grade must be between 0 and 100.\n";

            if (!read_integer("Grade: ", student.grade)) {
                return;
            }
        }

        students.push_back(student);
    }

    ppois::sorting::merge_sort(
        students,
        [](const Student& left, const Student& right) {
            return left.grade < right.grade;
        }
    );

    std::cout << "\nStudents sorted by grade:\n";

    for (const Student& student : students) {
        std::cout << student.name << ": " << student.grade << '\n';
    }
}

void sorting_menu() {
    while (true) {
        std::cout << "\n========== SORTING ALGORITHMS ==========\n"
                  << "1. Merge Sort\n"
                  << "2. Bozo Sort\n"
                  << "3. Sort Student objects by grade\n"
                  << "0. Return to main menu\n";

        int choice = 0;

        if (!read_integer("Select an option: ", choice)) {
            return;
        }

        switch (choice) {
            case 1:
                demonstrate_merge_sort();
                break;
            case 2:
                demonstrate_bozo_sort();
                break;
            case 3:
                demonstrate_student_sort();
                break;
            case 0:
                return;
            default:
                std::cout << "Unknown option. Please try again.\n";
                break;
        }
    }
}

void display_graph(const Graph& graph) {
    std::cout << "\n" << graph << '\n';

    std::cout << "Vertices (forward iteration): ";
    for (auto it = graph.cbegin(); it != graph.cend(); ++it) {
        std::cout << *it << ' ';
    }

    std::cout << "\nVertices (reverse iteration): ";
    for (auto it = graph.crbegin(); it != graph.crend(); ++it) {
        std::cout << *it << ' ';
    }

    std::cout << "\nEdges (reverse iteration): ";
    for (auto it = graph.edges_crbegin();
         it != graph.edges_crend();
         ++it) {
        const auto edge = *it;
        std::cout << '(' << edge.first << " -> " << edge.second << ") ";
    }

    std::cout << '\n';
}

void add_vertex(Graph& graph) {
    int value = 0;

    if (!read_integer("Vertex value: ", value)) {
        return;
    }

    graph.add_vertex(value);
    std::cout << "Vertex added successfully.\n";
}

void remove_vertex(Graph& graph) {
    int value = 0;

    if (!read_integer("Vertex value to remove: ", value)) {
        return;
    }

    graph.remove_vertex(value);
    std::cout << "Vertex and its connected edges removed.\n";
}

void add_edge(Graph& graph) {
    int source = 0;
    int destination = 0;

    if (!read_integer("Source vertex: ", source)
        || !read_integer("Destination vertex: ", destination)) {
        return;
    }

    graph.add_edge(source, destination);
    std::cout << "Directed edge added successfully.\n";
}

void remove_edge(Graph& graph) {
    int source = 0;
    int destination = 0;

    if (!read_integer("Source vertex: ", source)
        || !read_integer("Destination vertex: ", destination)) {
        return;
    }

    graph.remove_edge(source, destination);
    std::cout << "Directed edge removed successfully.\n";
}

void check_vertex(const Graph& graph) {
    int value = 0;

    if (!read_integer("Vertex value: ", value)) {
        return;
    }

    std::cout << (graph.contains_vertex(value)
        ? "Vertex exists.\n"
        : "Vertex does not exist.\n");
}

void check_edge(const Graph& graph) {
    int source = 0;
    int destination = 0;

    if (!read_integer("Source vertex: ", source)
        || !read_integer("Destination vertex: ", destination)) {
        return;
    }

    std::cout << (graph.contains_edge(source, destination)
        ? "Directed edge exists.\n"
        : "Directed edge does not exist.\n");
}

void display_vertex_degrees(const Graph& graph) {
    int value = 0;

    if (!read_integer("Vertex value: ", value)) {
        return;
    }

    std::cout << "Incoming degree: " << graph.in_degree(value) << '\n'
              << "Outgoing degree: " << graph.out_degree(value) << '\n'
              << "Total degree: " << graph.degree(value) << '\n';
}

void display_edge_degree(const Graph& graph) {
    int source = 0;
    int destination = 0;

    if (!read_integer("Source vertex: ", source)
        || !read_integer("Destination vertex: ", destination)) {
        return;
    }

    std::cout << "Edge degree: "
              << graph.edge_degree(source, destination) << '\n';
}

void graph_menu(Graph& graph) {
    while (true) {
        std::cout << "\n========== DIRECTED GRAPH ==========\n"
                  << "1. Add vertex\n"
                  << "2. Remove vertex\n"
                  << "3. Add directed edge\n"
                  << "4. Remove directed edge\n"
                  << "5. Display graph and iterate over its elements\n"
                  << "6. Display vertex and edge counts\n"
                  << "7. Check vertex existence\n"
                  << "8. Check directed edge existence\n"
                  << "9. Display vertex degrees\n"
                  << "10. Display edge degree\n"
                  << "11. Clear graph\n"
                  << "0. Return to main menu\n";

        int choice = 0;

        if (!read_integer("Select an option: ", choice)) {
            return;
        }

        if (choice == 0) {
            return;
        }

        try {
            switch (choice) {
                case 1:
                    add_vertex(graph);
                    break;
                case 2:
                    remove_vertex(graph);
                    break;
                case 3:
                    add_edge(graph);
                    break;
                case 4:
                    remove_edge(graph);
                    break;
                case 5:
                    display_graph(graph);
                    break;
                case 6:
                    std::cout << "Vertices: " << graph.vertex_count()
                              << "\nEdges: " << graph.edge_count()
                              << "\nEmpty: "
                              << (graph.empty() ? "yes" : "no") << '\n';
                    break;
                case 7:
                    check_vertex(graph);
                    break;
                case 8:
                    check_edge(graph);
                    break;
                case 9:
                    display_vertex_degrees(graph);
                    break;
                case 10:
                    display_edge_degree(graph);
                    break;
                case 11:
                    graph.clear();
                    std::cout << "Graph cleared successfully.\n";
                    break;
                default:
                    std::cout << "Unknown option. Please try again.\n";
                    break;
            }
        } catch (const std::exception& error) {
            std::cout << "Operation failed: " << error.what() << '\n';
        }
    }
}

}  // namespace

int main() {
    try {
        Graph graph;

        std::cout << "PPOIS LAB 4 - GENERIC PROGRAMMING\n";

        while (true) {
            std::cout << "\n========== MAIN MENU ==========\n"
                      << "1. Sorting algorithms\n"
                      << "2. Directed graph\n"
                      << "0. Exit\n";

            int choice = 0;

            if (!read_integer("Select an option: ", choice)) {
                break;
            }

            switch (choice) {
                case 1:
                    sorting_menu();
                    break;
                case 2:
                    graph_menu(graph);
                    break;
                case 0:
                    std::cout << "Exiting PPOIS Lab 4. Goodbye!\n";
                    return 0;
                default:
                    std::cout << "Unknown option. Please try again.\n";
                    break;
            }
        }

        std::cout << "\nInput stream closed. Exiting.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Fatal error: unknown exception.\n";
        return 1;
    }
}
