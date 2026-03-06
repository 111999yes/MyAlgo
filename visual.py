import subprocess


# f = open('filemap.txt', 'r')
# numberOfVertex, numberOfEdges = map(int, f.readline().split())
# print(numberOfVertex, numberOfEdges, sep = ", ")
# for line in f.readlines():
#     print(line, end = '')
# f.close()

process = subprocess.Popen(['./a.out'], stdout = subprocess.PIPE, text = True, bufsize = 1)
for line_str in iter(process.stdout.readline, ''):
    print(line_str, "in python", sep = "")