#include "graph.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

int main(){
    campus::Graph graph;
    for(const char* location:{"A","B","C","D","Isolated"})graph.addLocation(location);
    graph.connect("A","B",2);graph.connect("B","C",3);graph.connect("A","C",10);graph.connect("C","D",4);
    auto route=graph.shortestPath("A","D");
    assert(route && route->metres==9 && route->stops==std::vector<std::string>({"A","B","C","D"}));
    auto bfs=graph.fewestWalkways("A","D");
    assert(bfs && bfs->metres==14 && bfs->stops==std::vector<std::string>({"A","C","D"}));
    assert(graph.shortestPath("A","A")->metres==0);
    assert(graph.fewestWalkways("A","A")->stops.size()==1);
    assert(!graph.shortestPath("A","Isolated"));
    assert(!graph.fewestWalkways("A","Isolated"));
    assert(graph.closePath("B","A"));assert(!graph.closePath("A","B"));
    assert(graph.shortestPath("A","D")->metres==14);
    assert(graph.closePath("C","D"));assert(!graph.shortestPath("A","D"));
    graph.reopenAll();assert(graph.shortestPath("A","D")->metres==9);
    bool invalid=false;try{graph.connect("A","D",-1);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);
    invalid=false;try{graph.connect("A","B",4);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);
    invalid=false;try{graph.shortestPath("A","Unknown");}catch(const std::invalid_argument&){invalid=true;}assert(invalid);
    assert(campus::sampleCampus().shortestPath("Main Gate","Computer Lab")->metres==290);
    std::cout<<"All route planner tests passed.\n";
}
