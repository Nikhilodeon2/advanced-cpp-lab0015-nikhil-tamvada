#include "project/graph.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (containsVertex(vertex)) {
        return false;
    }
    adjacency_.emplace(vertex, std::vector<Vertex>{});
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);

    if (containsEdge(from, to)) {
        return false;
    }

    adjacency_.at(from).push_back(to);
    weights_.emplace(std::make_pair(from, to), weight);
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }

    adjacency_.erase(vertex);

    for (auto& [source, neighbors] : adjacency_) {
        neighbors.erase(
            std::remove(neighbors.begin(), neighbors.end(), vertex),
            neighbors.end());

        for (auto it = weights_.begin(); it != weights_.end();) {
            if (it->first.first == source && it->first.second == vertex) {
                it = weights_.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto it = weights_.begin(); it != weights_.end();) {
        if (it->first.first == vertex || it->first.second == vertex) {
            it = weights_.erase(it);
        } else {
            ++it;
        }
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsEdge(from, to)) {
        return false;
    }

    auto& neighbors = adjacency_.at(from);
    neighbors.erase(
        std::remove(neighbors.begin(), neighbors.end(), to),
        neighbors.end());
    weights_.erase(std::make_pair(from, to));
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto source = adjacency_.find(from);
    if (source == adjacency_.end()) {
        return false;
    }
    return weights_.find(std::make_pair(from, to)) != weights_.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    auto source = adjacency_.find(vertex);
    if (source == adjacency_.end()) {
        return {};
    }

    std::vector<Vertex> result = source->second;
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto edge = weights_.find(std::make_pair(from, to));
    if (edge == weights_.end()) {
        throw std::invalid_argument("Edge does not exist");
    }
    return edge->second;
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;

    visited.insert(start);
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);

        for (const auto& neighbor : neighbors(current)) {
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> pending;
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();

        if (!visited.insert(current).second) {
            continue;
        }
        result.push_back(current);

        auto adjacent = neighbors(current);
        for (auto it = adjacent.rbegin(); it != adjacent.rend(); ++it) {
            if (!visited.count(*it)) {
                pending.push(*it);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    if (from == to) {
        return true;
    }

    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;
    visited.insert(from);
    pending.push(from);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        for (const auto& neighbor : neighbors(current)) {
            if (neighbor == to) {
                return true;
            }
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    if (from == to) {
        return {from};
    }

    const auto edgeList = edges();
    const auto vertexList = vertices();
    std::unordered_map<Vertex, int> distance;
    std::unordered_map<Vertex, Vertex> previous;

    for (const auto& vertex : vertexList) {
        distance.emplace(vertex, std::numeric_limits<int>::max());
    }
    distance[from] = 0;

    for (std::size_t iteration = 0; iteration + 1 < vertexList.size(); ++iteration) {
        bool changed = false;
        for (const auto& [source, destination] : edgeList) {
            if (distance[source] == std::numeric_limits<int>::max()) {
                continue;
            }

            const int candidate =
                distance[source] + weights_.at(std::make_pair(source, destination));
            if (candidate < distance[destination]) {
                distance[destination] = candidate;
                previous[destination] = source;
                changed = true;
            }
        }

        if (!changed) {
            break;
        }
    }

    if (distance[to] == std::numeric_limits<int>::max()) {
        return {};
    }

    for (const auto& [source, destination] : edgeList) {
        if (distance[source] == std::numeric_limits<int>::max()) {
            continue;
        }
        const int candidate =
            distance[source] + weights_.at(std::make_pair(source, destination));
        if (candidate < distance[destination] &&
            (destination == to || hasPath(destination, to))) {
            return {};
        }
    }

    std::vector<Vertex> path;
    Vertex current = to;
    while (true) {
        path.push_back(current);
        if (current == from) {
            break;
        }
        auto predecessor = previous.find(current);
        if (predecessor == previous.end()) {
            return {};
        }
        current = predecessor->second;
    }
    std::reverse(path.begin(), path.end());
    return path;
}
