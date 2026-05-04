import networkx as nx
import matplotlib.pyplot as plt

# Simulation de connexions reseau (IP source -> IP destination)
G = nx.DiGraph()

# Comportement normal : PC-42 parle a 3 machines
connexions_normales = [
    ("192.168.1.42", "10.0.0.1", {"weight": 120}),
    ("192.168.1.42", "10.0.0.2", {"weight": 45}),
    ("192.168.1.42", "10.0.0.3", {"weight": 80}),
]

# Comportement anormal : PC-42 parle soudain a 10 machines inconnues
connexions_anormales = [
    ("192.168.1.42", f"172.16.0.{i}", {"weight": 5}) for i in range(10)
]

G.add_edges_from(connexions_normales + connexions_anormales)

# Calcul du degre sortant de PC-42
degre_sortant = G.out_degree("192.168.1.42")
print(f"Degre sortant de PC-42 : {degre_sortant}")
print(f"Noeuds dans le graphe  : {G.number_of_nodes()}")
print(f"Aretes dans le graphe  : {G.number_of_edges()}")

# Detection d anomalie simple
SEUIL = 5
if degre_sortant > SEUIL:
    print(f"ALERTE : degre sortant {degre_sortant} depasse le seuil {SEUIL}")

# Visualisation
plt.figure(figsize=(12, 8))
pos = nx.spring_layout(G, seed=42)
couleurs = ["red" if n == "192.168.1.42" else "lightblue" for n in G.nodes()]
nx.draw(G, pos, with_labels=True, node_color=couleurs,
        node_size=800, font_size=7, arrows=True)
plt.title("Graphe de connexions reseau - detection mouvement lateral")
plt.savefig("graph_demo.png", dpi=100, bbox_inches="tight")
print("Graphe sauvegarde dans graph_demo.png")
