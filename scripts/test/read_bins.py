import os
import sys
from google.protobuf import json_format

# Add the protos folder to sys.path
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "protos"))

import setup_pb2
import session_pb2

def read_setup(file_path):
    with open(file_path, "rb") as f:
        data = f.read()
    proto = setup_pb2.SetupProto()
    proto.ParseFromString(data)
    print("SetupProto content:")
    print(json_format.MessageToJson(proto))

def read_session(file_path):
    with open(file_path, "rb") as f:
        data = f.read()
    proto = session_pb2.SessionProto()
    proto.ParseFromString(data)
    print("SessionProto content:")
    print(json_format.MessageToJson(proto))

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python read_bins.py <setup|session> <file_path>")
        sys.exit(1)

    mode = sys.argv[1]
    file_path = sys.argv[2]
    if mode == "setup":
        read_setup(file_path)
    elif mode == "session":
        read_session(file_path)
    else:
        print("Unknown mode. Use 'setup' or 'session'")


# python read_bins.py setup /home/pranjal/.local/share/enc/.run/setup/context.bin
