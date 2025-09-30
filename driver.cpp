    #include "graph.h"
    #include <iostream>
    #include <sstream>
    #include <string>
    #include <iomanip>

    int main() {
        Graph graph;  
        std::string line;

        while (getline(std::cin, line)) {
            std::istringstream iss(line);
            std::string command;
            iss >> command;

            if (command == "insert") {
                int a, b;
                double d, s;
                if (iss >> a >> b >> d >> s) {
                    graph.insert(a, b, d, s);
                    std::cout << "success" << std::endl;
                }
            } else if (command == "load") {
                std::string filename;
                if (iss >> filename) {
                    graph.load(filename);
                    std::cout << "success" << std::endl;
                }
            } else if (command == "traffic") {
                int a, b;
                double adjustmentFactor; 
                if (iss >> a >> b >> adjustmentFactor){
                    std::cout << (graph.traffic(a, b, adjustmentFactor) ? "success" : "failure") << std::endl;
                } 
            } else if (command == "print") {
                int a;
                if (iss >> a) {
                    graph.printAdjacentVertices(a);
                }
            } else if (command == "delete") {
                int a;
                if (iss >> a) {
                    if(graph.deleteVertex(a)){
                        std::cout << "success" << std::endl; 
                    } else {
                        std::cout << "failure" << std::endl; 
                    }
                }
            } else if (command == "path") {
                int a, b;
                if (iss >> a >> b) {
                    graph.path(a, b); 
                }
            } else if (command == "lowest") {
                int a, b;
                if (iss >> a >> b) {
                    double distance = graph.lowest(a, b);
                    if (distance != -1) {
                        std::cout << std::fixed << std::setprecision(3) << distance << std::endl;
                    } else {
                        std::cout << "failure" << std::endl;
                    }
                }
            } else if (command == "update"){
                std::string filename; 
                iss >> filename; 
                std::cout << (graph.update(filename) ? "success" : "failure") << std::endl; 
            } else if (command == "exit") {
                break;
            }
        }

        return 0;
    }