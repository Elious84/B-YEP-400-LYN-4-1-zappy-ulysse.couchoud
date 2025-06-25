import socket
import threading

def handle_client(client_socket, server_host, server_port):
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server_socket.connect((server_host, server_port))

    def forward(src, dst, direction):
        while True:
            data = src.recv(4096)
            if not data:
                break
            print(f"[{direction}] {data}")
            dst.sendall(data)

    threading.Thread(target=forward, args=(client_socket, server_socket, "Client → Serveur")).start()
    threading.Thread(target=forward, args=(server_socket, client_socket, "Serveur → Client")).start()

proxy = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
proxy.bind(("localhost", 2021))  # port sur lequel la GUI se connectera
proxy.listen(5)

print("Proxy TCP en attente...")
while True:
    client, addr = proxy.accept()
    threading.Thread(target=handle_client, args=(client, "127.0.0.1", 5678)).start()  # 5678 = port du vrai serveur
