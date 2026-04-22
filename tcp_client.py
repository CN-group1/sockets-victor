import socket

SERVER_IP = "100.88.131.28"   # TODO: replace with your partner's ZeroTier IP
SERVER_PORT = 8080
BUFFER_SIZE = 1024       # Match your partner's C/C++ buffer size (usually 1024)

def main():
    client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    try:
        print(f"[*] Connecting to {SERVER_IP}:{SERVER_PORT}...")
        client_socket.connect((SERVER_IP, SERVER_PORT))
        print("[+] Connected to C/C++ server.")

        print("[*] Type your message and press Enter to send. Type 'quit' to exit.\n")

        while True:
            message = input("Enter message: ")

            if message.lower() == "quit":
                print("[*] Closing connection...")
                break

            # C servers use recv() which reads raw bytes — append \n so the
            # server knows the message is complete (common C pattern with fgets/recv)
            payload = (message + "\n").encode("utf-8")
            client_socket.sendall(payload)
            print(f"[>] Sent: {message}")

            # Receive response — C server sends a plain byte array, decode as UTF-8
            response = client_socket.recv(BUFFER_SIZE)
            if not response:
                print("[-] Server closed the connection.")
                break

            # Strip null bytes (\x00) that C may pad into the buffer
            decoded = response.decode("utf-8").rstrip("\x00\n")
            print(f"[<] Server replied: {decoded}\n")

    except ConnectionRefusedError:
        print("[-] Connection refused. Is the server running?")
    except Exception as e:
        print(f"[-] Error: {e}")
    finally:
        client_socket.close()
        print("[*] Connection closed.")

if __name__ == "__main__":
    main()