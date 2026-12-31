#include "graph.hpp"
#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <unordered_map>

namespace campus {
void Graph::addLocation(const std::string& name) {
    if(name.empty())throw std::invalid_argument("Location name cannot be empty.");
    adjacency.try_emplace(name);
}
bool Graph::contains(const std::string& name)const{return adjacency.count(name)>0;}
std::vector<std::string> Graph::locations()const{
    std::vector<std::string> result;for(const auto& [name,edges]:adjacency)result.push_back(name);return result;
}
std::vector<Edge> Graph::neighbours(const std::string& name)const{
    if(!contains(name))throw std::invalid_argument("Unknown location.");
    std::vector<Edge> result;
    for(const auto& edge:adjacency.at(name))if(!isClosed(name,edge.to))result.push_back(edge);
    return result;
}
std::pair<std::string,std::string> Graph::key(const std::string& a,const std::string& b){return a<b?std::make_pair(a,b):std::make_pair(b,a);}
bool Graph::hasEdge(const std::string& a,const std::string& b)const{
    if(!contains(a))return false;
    const auto& edges=adjacency.at(a);return std::any_of(edges.begin(),edges.end(),[&](const Edge& edge){return edge.to==b;});
}
bool Graph::isClosed(const std::string& a,const std::string& b)const{return closed.count(key(a,b))>0;}
void Graph::connect(const std::string& a,const std::string& b,int metres){
    if(!contains(a)||!contains(b)||a==b||metres<=0)throw std::invalid_argument("Use two known locations and a positive distance.");
    if(hasEdge(a,b))throw std::invalid_argument("Walkway already exists.");
    adjacency.at(a).push_back({b,metres});adjacency.at(b).push_back({a,metres});
}
bool Graph::closePath(const std::string& a,const std::string& b){if(!hasEdge(a,b))return false;return closed.insert(key(a,b)).second;}
void Graph::reopenAll(){closed.clear();}

std::optional<Route> Graph::shortestPath(const std::string& from,const std::string& to) const {
    if(!contains(from)||!contains(to))throw std::invalid_argument("Unknown location.");
    using Entry=std::pair<long long,std::string>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> heap;
    std::unordered_map<std::string,long long> distance;
    std::unordered_map<std::string,std::string> parent;
    distance[from]=0;heap.push({0,from});
    while(!heap.empty()){
        auto [dist,u]=heap.top();heap.pop();
        if(dist!=distance.at(u))continue; // ignore stale priority-queue entries
        if(u==to)break;
        for(const Edge& edge:neighbours(u)){
            const long long candidate=dist+edge.metres;
            if(!distance.count(edge.to)||candidate<distance.at(edge.to)){
                distance[edge.to]=candidate;parent[edge.to]=u;heap.push({candidate,edge.to});
            }
        }
    }
    if(!distance.count(to))return std::nullopt;
    if(distance.at(to)>std::numeric_limits<int>::max())throw std::overflow_error("Route distance too large.");
    std::vector<std::string> path;
    for(std::string u=to;;u=parent.at(u)){path.push_back(u);if(u==from)break;}
    std::reverse(path.begin(),path.end());
    return Route{path,static_cast<int>(distance.at(to))};
}

std::optional<Route> Graph::fewestWalkways(const std::string& from,const std::string& to) const {
    if(!contains(from)||!contains(to))throw std::invalid_argument("Unknown location.");
    std::queue<std::string> q;
    std::map<std::string,std::string> parent;
    std::map<std::string,long long> travelled;
    q.push(from);travelled[from]=0;
    while(!q.empty()){
        const auto u=q.front();q.pop();if(u==to)break;
        for(const Edge& edge:neighbours(u)){
            if(travelled.count(edge.to))continue;
            parent[edge.to]=u;travelled[edge.to]=travelled.at(u)+edge.metres;q.push(edge.to);
        }
    }
    if(!travelled.count(to))return std::nullopt;
    if(travelled.at(to)>std::numeric_limits<int>::max())throw std::overflow_error("Route distance too large.");
    std::vector<std::string> path;
    for(std::string u=to;;u=parent.at(u)){path.push_back(u);if(u==from)break;}
    std::reverse(path.begin(),path.end());
    return Route{path,static_cast<int>(travelled.at(to))};
}
Graph sampleCampus(){
    Graph graph;
    for(const char* name:{"Main Gate","Library","Academic Block","Cafeteria","Sports Centre","Hostel","Computer Lab","Auditorium"})graph.addLocation(name);
    graph.connect("Main Gate","Library",170);
    graph.connect("Main Gate","Academic Block",280);
    graph.connect("Library","Computer Lab",120);
    graph.connect("Academic Block","Computer Lab",90);
    graph.connect("Academic Block","Auditorium",200);
    graph.connect("Library","Cafeteria",150);
    graph.connect("Cafeteria","Hostel",240);
    graph.connect("Hostel","Sports Centre",310);
    graph.connect("Auditorium","Sports Centre",280);
    graph.connect("Computer Lab","Cafeteria",100);
    graph.connect("Library","Hostel",520);
    return graph;
}
}
