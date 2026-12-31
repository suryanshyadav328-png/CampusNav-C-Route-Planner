#ifndef CAMPUSNAV_GRAPH_HPP
#define CAMPUSNAV_GRAPH_HPP
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace campus {
struct Edge { std::string to; int metres; };
struct Route { std::vector<std::string> stops; int metres; };

class Graph {
public:
    void addLocation(const std::string& name);
    void connect(const std::string& a, const std::string& b, int metres);
    bool contains(const std::string& name) const;
    std::vector<std::string> locations() const;
    std::vector<Edge> neighbours(const std::string& name) const;
    bool closePath(const std::string& a, const std::string& b);
    void reopenAll();
    std::optional<Route> shortestPath(const std::string& from,const std::string& to) const;
    std::optional<Route> fewestWalkways(const std::string& from,const std::string& to) const;
private:
    std::map<std::string,std::vector<Edge>> adjacency;
    std::set<std::pair<std::string,std::string>> closed;
    static std::pair<std::string,std::string> key(const std::string& a,const std::string& b);
    bool hasEdge(const std::string& a,const std::string& b) const;
    bool isClosed(const std::string& a,const std::string& b) const;
};
Graph sampleCampus();
}
#endif
