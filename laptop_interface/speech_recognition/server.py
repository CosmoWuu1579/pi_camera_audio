import socket, struct
from model import Whisper

class Connection:
    def __init__(self, desired_port : int = 8000):
        self.server_socket : socket.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.server_socket.bind(("0.0.0.0", desired_port)) # binding
        self.server_socket.listen()


def recv_all(conn : socket.socket, n : int) -> bytes:    
    if n < 0:
        raise RuntimeError(f"Bad n value {n}")
    data : bytearray = bytearray() # stores bytes (duh)
    added : int = 0
    while added < n:
        chunk : bytes = conn.recv(n - added)
        if not chunk:
            raise ConnectionError("Pi disconnected")
        data.extend(chunk)
        added += len(chunk)
    return bytes(data)

def send_all(conn : socket.socket, data : bytes) -> bool:
    sent : int = 0
    while sent < len(data):
        sent += conn.send(data[sent:])
    return True

def recv_bytes(conn : socket.socket) -> bytes:
    size_bytes : bytes = recv_all(conn, 4)
    actual_size : int = struct.unpack("<I", size_bytes)[0]
    return recv_all(conn, actual_size)

def send_bytes(conn : socket.socket, data : bytes) -> None:
    send_all(conn, struct.pack("<I", len(data)) + data)


def main():
    model = Whisper()
    server : Connection = Connection()
    print("Waiting to connect to pi")
    (conn , address) = server.server_socket.accept()
    print(f"Connected to address {address}")
    with conn: # we use `with` so that even with an error, the conn.close() gets called
        try:
            cnt : int = 0
            while True:
                print("Waiting for a new wave form")
                wav : bytes = recv_bytes(conn)
                with open(f"recieved{cnt}.wav", "wb") as f:
                    f.write(wav)
                path = f"recieved{cnt}.wav"
                text = model.run_path(path)
                print(f"Saved new wav form into recieved{cnt}.wav")
                cnt += 1
                if (len(text) % 3 == 1):
                    send_bytes(conn, f"{text} 2".encode())
                elif len(text) % 3 == 2:
                    send_bytes(conn, f"{text} 1".encode())
                else:
                    send_bytes(conn, f"{text} 0".encode())
        except ConnectionError as e:
            print(e)

if __name__ == "__main__":
    main()



