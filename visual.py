import subprocess
import re
import networkx as nx
import matplotlib.pyplot as plt


# f = open('filemap.txt', 'r')
# numberOfVertex, numberOfEdges = map(int, f.readline().split())
# print(numberOfVertex, numberOfEdges, sep = ", ")
# for line in f.readlines():
#     print(line, end = '')
# f.close()

process = subprocess.Popen(['./a.out'], stdout = subprocess.PIPE, text = True, bufsize = 1)
start = False
record = False
Vertexs_string = []
for line_str in iter(process.stdout.readline, ''):
    line = line_str
    line_str = line_str.rstrip("\n")
    if not start and line_str != 'Graph start':
        print(line, end = "")    
    if line_str == 'Graph end':
        start = False
        print("python end")
    if start:
        if line_str == "Vertex {":
            vertex = ""
        elif line_str == "}":
            Vertexs_string.append(vertex)
        else:
            vertex += line_str 
    
    if line_str == 'Graph start':
        start = True
        print("python start")
    
Vertexs = []
for element in Vertexs_string:
    OriIdx = int(re.search(r'OriIdx:\s*(\d+)', element).group(1))
    dir = int(re.search(r'dir:\s*(\d+)', element).group(1))
    RealIdx = int(re.search(r'RealIdx:\s*(\d+)', element).group(1))
    edges = []
    for w, t in re.findall(r'weight\s*:\s*(\d+),\s*terminal\s*:\s*(\d+)', element):
        edges.append([int(w), int(t)])
    Vertexs.append([OriIdx, dir, RealIdx] + edges)

    
relative_dir = []
for vertex in Vertexs:
    for edge in vertex[3:]:
        if Vertexs[edge[1]][0] > vertex[0]:
            relative_dir.append([vertex[0], Vertexs[edge[1]][0], vertex[1]])


center_x = [0 for _ in range(len(Vertexs))]
center_y = [0 for _ in range(len(Vertexs))]

G = nx.DiGraph()
pos = {}
GROUP_SPACING = 10
delta = 3

for vertex in Vertexs:
    OriIdx = vertex[0]
    dir = vertex[1]
    RealIdx = vertex[2]
    G.add_node(RealIdx, direction = dir, group = OriIdx)

    #找是否有相鄰的邊，更新那個大點的center
    for r_dir in relative_dir:
        if OriIdx == r_dir[0]:
            if r_dir[2] == 0:
                center_x[r_dir[1]] = center_x[OriIdx]
                center_y[r_dir[1]] = center_y[OriIdx] + GROUP_SPACING
            elif r_dir[2] == 1:
                center_x[r_dir[1]] = center_x[OriIdx] + GROUP_SPACING
                center_y[r_dir[1]] = center_y[OriIdx]
            elif r_dir[2] == 2:
                center_x[r_dir[1]] = center_x[OriIdx]
                center_y[r_dir[1]] = center_y[OriIdx] - GROUP_SPACING
            elif r_dir[2] == 3:
                center_x[r_dir[1]] = center_x[OriIdx] - GROUP_SPACING
                center_y[r_dir[1]] = center_y[OriIdx] 

    #決定小點的位置
    if dir == 0:
        pos[RealIdx] = (center_x[OriIdx], center_y[OriIdx] + delta)
    elif dir == 1:
        pos[RealIdx] = (center_x[OriIdx] + delta, center_y[OriIdx])
    elif dir == 2:
        pos[RealIdx] = (center_x[OriIdx], center_y[OriIdx] - delta)
    elif dir == 3:
        pos[RealIdx] = (center_x[OriIdx] - delta, center_y[OriIdx])

    for edge in vertex[3:]:
        G.add_edge(RealIdx, edge[1], weight = edge[0]) 


plt.figure(figsize=(10, 10))
nx.draw_networkx_nodes(G, pos, node_size=400, node_color='lightblue')
# 畫出標籤 (節點名稱)
nx.draw_networkx_labels(G, pos, font_size=8)
# 畫出邊 (箭頭)
# 畫出權重
inter_edges = []
intra_edges = []
for u, v in G.edges():
    if abs(u - v) > 3: 
        inter_edges.append((u, v))
    else:
        intra_edges.append((u, v))

intra_labels = {(u, v): d['weight'] for u, v, d in G.edges(data=True) if (u, v) in intra_edges}
inter_labels = {(u, v): d['weight'] for u, v, d in G.edges(data=True) if (u, v) in inter_edges}

nx.draw_networkx_edges(G, pos, edgelist=intra_edges, arrowstyle='->', arrowsize=10, edge_color='gray', connectionstyle='arc3,rad=0')
nx.draw_networkx_edges(G, pos, edgelist=inter_edges, arrowstyle='->', arrowsize=10, edge_color='black', connectionstyle='arc3,rad=0.2')

nx.draw_networkx_edge_labels(
    G, pos, 
    edge_labels=intra_labels, 
    label_pos=0.5, 
    rotate=False, 
    font_size=8,
    bbox=dict(facecolor='white', edgecolor='none', alpha=0.5, pad=0.2), 
    horizontalalignment='center',
    verticalalignment='center'
)

nx.draw_networkx_edge_labels(
    G, pos, 
    edge_labels=inter_labels, 
    label_pos=0.2975, 
    rotate=False, 
    font_size=8,
    bbox=dict(facecolor='white', edgecolor='none', alpha=0.5, pad=0.2), 
    horizontalalignment='center',
    verticalalignment='center'
)
plt.axis('off')
plt.savefig('static_graph.png', dpi=300, bbox_inches='tight')
