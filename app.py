import serial
import serial.tools.list_ports
import threading

def list_ports():
    ports = serial.tools.list_ports.comports()
    for i, p in enumerate(ports):
        print(f"  [{i}] {p.device} - {p.description}")
    return ports

def receive_thread(ser, stop_event):
    while not stop_event.is_set():
        try:
            if ser.in_waiting:
                data = ser.read(ser.in_waiting).decode('utf-8', errors='ignore')
                print(data, end='', flush=True)
        except:
            break

def main():
    print("=== Simon Says Terminal ===\n")
    print("Available ports:")
    ports = list_ports()

    if not ports:
        print("No ports found")
        return

    idx = int(input("\nSelect port number: "))
    port = ports[idx].device

    try:
        ser = serial.Serial(port, baudrate=9600, bytesize=8,
                            parity='N', stopbits=1, timeout=0.1)
        print(f"Connected to {port} at 9600 8N1\n")
    except Exception as e:
        print(f"Failed to open port: {e}")
        return

    stop_event = threading.Event()
    rx_thread = threading.Thread(target=receive_thread, args=(ser, stop_event))
    rx_thread.daemon = True
    rx_thread.start()

    print("Type 's' to start, Ctrl+C to quit\n")

    try:
        while True:
            cmd = input()
            if cmd:
                ser.write((cmd + '\n').encode('utf-8'))
    except KeyboardInterrupt:
        print("\nDisconnected")
    finally:
        stop_event.set()
        ser.close()

if __name__ == "__main__":
    main()