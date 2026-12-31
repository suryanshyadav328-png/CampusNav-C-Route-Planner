#include "graph.hpp"
#include <iostream>
#include <string>
#include <vector>

using campus::Graph;
std::optional<std::string> chooseLocation(const std::vector<std::string>& locations,const std::string& prompt){
    std::cout<<prompt<<" (1-"<<locations.size()<<", or 0 to cancel): ";
    std::string value;
    if(!std::getline(std::cin,value))return std::nullopt;
    try{
        std::size_t used=0;const int i=std::stoi(value,&used);
        if(used!=value.size()||i<0||static_cast<std::size_t>(i)>locations.size())throw std::invalid_argument("invalid");
        if(i==0)return std::nullopt;
        return locations.at(static_cast<std::size_t>(i-1));
    }catch(const std::exception&){std::cout<<"Invalid location number.\n";return std::nullopt;}
}
void listLocations(const std::vector<std::string>& names){for(std::size_t i=0;i<names.size();++i)std::cout<<i+1<<". "<<names[i]<<'\n';}
void showRoute(const std::optional<campus::Route>& route){
    if(!route){std::cout<<"No available route. Try reopening the closed walkways.\n";return;}
    std::cout<<"Route: ";for(std::size_t i=0;i<route->stops.size();++i){if(i)std::cout<<" -> ";std::cout<<route->stops[i];}
    std::cout<<"\nTotal distance: "<<route->metres<<" m\nWalkways: "<<route->stops.size()-1<<"\n";
}
int main(){
    Graph graph=campus::sampleCampus();
    const auto locations=graph.locations();
    std::cout<<"CAMPUSNAV | Graph route planner\nFictional sample campus (not real-world navigation)\n";
    for(;;){
        std::cout<<"\n1. Shortest walking distance (Dijkstra)\n2. Fewest walkways (BFS)\n3. List locations and open connections\n4. Close a walkway\n5. Reopen all walkways\n0. Exit\nChoose an option: ";
        std::string option;if(!std::getline(std::cin,option)||option=="0")break;
        if(option=="3"){
            for(const auto& name:locations){
                std::cout<<name<<": ";
                for(const auto& edge:graph.neighbours(name))std::cout<<edge.to<<" ("<<edge.metres<<" m)  ";
                std::cout<<'\n';
            }
            continue;
        }
        if(option=="5"){graph.reopenAll();std::cout<<"All walkways are open.\n";continue;}
        if(option=="1"||option=="2"||option=="4"){
            listLocations(locations);
            const auto from=chooseLocation(locations,"Start");if(!from)continue;
            const auto to=chooseLocation(locations,"Destination");if(!to)continue;
            if(option=="4"){
                std::cout<<(graph.closePath(*from,*to)?"Walkway closed.\n":"No open direct walkway exists between those locations.\n");
            }else showRoute(option=="1"?graph.shortestPath(*from,*to):graph.fewestWalkways(*from,*to));
        }else std::cout<<"Choose a valid menu option.\n";
    }
    std::cout<<"Goodbye.\n";
}
