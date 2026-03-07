import subprocess
import re
import networkx as nx

def Execute_and_Parse(dir_map):

    process = subprocess.Popen(['./a.out'], stdout = subprocess.PIPE, text = True, bufsize = 1)
    start = False
    Vertexs_string = []
    Paths = []
    readPath = False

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


        if readPath:
            raw_path = re.findall(r'路口\s+(\d+)\s+\(朝向\s+([a-zA-Z]+)\)', line_str)   
            pathIdx = []
            for idx_name, dir_name in raw_path:
                idx = int(idx_name)
                dir = dir_map.get(dir_name)
                pathIdx.append(idx*4+dir)
            Paths.append(pathIdx)
            readPath = False
        
        if re.search(r'最短路徑\s+#\d+: ', line_str) and not readPath:
            readPath = True
    
    Vertexs = []
    for element in Vertexs_string:
        OriIdx = int(re.search(r'OriIdx:\s*(\d+)', element).group(1))
        dir = int(re.search(r'dir:\s*(\d+)', element).group(1))
        RealIdx = int(re.search(r'RealIdx:\s*(\d+)', element).group(1))
        edges = []
        for w, t in re.findall(r'weight\s*:\s*(\d+),\s*terminal\s*:\s*(\d+)', element):
            edges.append([int(w), int(t)])
        Vertexs.append([OriIdx, dir, RealIdx] + edges)


    return Vertexs, Paths
