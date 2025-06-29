import socket
import threading

def handle_client(client_socket, addr):
    print(f"[+] Client connecté depuis {addr}")
    try:
        while True:
            message = input("Message à envoyer ('/quit' pour arrêter): ")
            if message == "/quit":
                print("[!] Déconnexion du client.")
                break
            client_socket.sendall(message.encode())
    except (ConnectionResetError, BrokenPipeError):
        print("[!] Le client s'est déconnecté.")
    finally:
        client_socket.close()

def start_server(host='127.0.0.1', port=9999):
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind((host, port))
    server.listen(1)
    print(f"[+] Serveur faux en ligne sur {host}:{port}. En attente de connexion...")

    try:
        while True:
            client_socket, addr = server.accept()
            thread = threading.Thread(target=handle_client, args=(client_socket, addr))
            thread.start()
    except KeyboardInterrupt:
        print("\n[!] Serveur arrêté.")
    finally:
        server.close()

if __name__ == "__main__":
    start_server()
