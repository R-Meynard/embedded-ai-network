#include <iostream>
#include <string>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>

struct ConnexionProps {
    int    nb_connexions;
    double volume_bytes;
    long   timestamp_last;
};

struct MachineProps {
    std::string ip;
};

using Graphe = boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS, MachineProps, ConnexionProps>;
using Noeud  = boost::graph_traits<Graphe>::vertex_descriptor;
using Arete  = boost::graph_traits<Graphe>::edge_descriptor;

int main() {
    Graphe g;

    Noeud pc42 = boost::add_vertex(g);
    g[pc42].ip = "192.168.1.42";

    Noeud srv1 = boost::add_vertex(g); g[srv1].ip = "10.0.0.1";
    Noeud srv2 = boost::add_vertex(g); g[srv2].ip = "10.0.0.2";
    Noeud srv3 = boost::add_vertex(g); g[srv3].ip = "10.0.0.3";

    Arete e1; bool ok;
    boost::tie(e1, ok) = boost::add_edge(pc42, srv1, g);
    g[e1] = {120, 1500.0, 1000};
    boost::tie(e1, ok) = boost::add_edge(pc42, srv2, g);
    g[e1] = {45, 500.0, 1001};
    boost::tie(e1, ok) = boost::add_edge(pc42, srv3, g);
    g[e1] = {80, 800.0, 1002};

    for (int i = 0; i < 10; i++) {
        Noeud cible = boost::add_vertex(g);
        g[cible].ip = "172.16.0." + std::to_string(i);
        boost::tie(e1, ok) = boost::add_edge(pc42, cible, g);
        g[e1] = {5, 50.0, 1100 + i};
    }

    int degre_sortant = boost::out_degree(pc42, g);
    std::cout << "Noeuds dans le graphe  : " << boost::num_vertices(g) << std::endl;
    std::cout << "Aretes dans le graphe  : " << boost::num_edges(g)    << std::endl;
    std::cout << "Degre sortant de PC-42 : " << degre_sortant           << std::endl;

    const int SEUIL = 5;
    if (degre_sortant > SEUIL) {
        std::cout << "ALERTE : degre sortant " << degre_sortant
                  << " depasse le seuil " << SEUIL << std::endl;
        std::cout << "Scenario probable : mouvement lateral / ransomware" << std::endl;
    }

    std::cout << "\nConnexions de PC-42 :" << std::endl;
    auto edges = boost::out_edges(pc42, g);
    for (auto it = edges.first; it != edges.second; ++it) {
        Noeud cible = boost::target(*it, g);
        std::cout << "  -> " << g[cible].ip
                  << "  (connexions: " << g[*it].nb_connexions
                  << ", volume: "      << g[*it].volume_bytes << " bytes)"
                  << std::endl;
    }

    return 0;
}
