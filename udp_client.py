import socket
import time

SERVER_IP = "100.88.131.28"  # TODO: replace with your partner's Tailscale IP
SERVER_PORT = 8081       # TODO: confirm port with your partner
BUFFER_SIZE = 1024
TOTAL_MESSAGES = 10

def main():
    # SOCK_DGRAM = UDP (no connection, no handshake)
    client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    # Set a timeout so recv doesn't block forever waiting for a reply
    client_socket.settimeout(2.0)

    try:
        print(f"[*] Sending {TOTAL_MESSAGES} UDP messages to {SERVER_IP}:{SERVER_PORT}")
        print("[*] Type 'quit' to exit early, or press Enter to start.\n")

        input("Press Enter to start sending...")

        sent_count = 0
        lost_count = 0

        for i in range(1, TOTAL_MESSAGES + 1):
            message = f"Message {i}/{TOTAL_MESSAGES}"
            payload = (message + "\n").encode("utf-8")

            # UDP has no connect() — sendto() includes the destination each time
            client_socket.sendto(payload, (SERVER_IP, SERVER_PORT))
            print(f"[>] Sent: {message}")
            sent_count += 1

            # Try to receive a reply (server may echo back)
            try:
                response, addr = client_socket.recvfrom(BUFFER_SIZE)
                decoded = response.decode("utf-8").rstrip("\x00\n")
                print(f"[<] Server replied: {decoded}")
            except socket.timeout:
                print(f"[!] No reply for message {i} (packet may be lost)")
                lost_count += 1

            # Small delay to avoid flooding — remove for full speed test
            time.sleep(0.05)

        print(f"\n[*] Done. Sent: {sent_count} | Lost (no reply): {lost_count}")

    except Exception as e:
        print(f"[-] Error: {e}")
    finally:
        client_socket.close()
        print("[*] Socket closed.")

if __name__ == "__main__":
    main()