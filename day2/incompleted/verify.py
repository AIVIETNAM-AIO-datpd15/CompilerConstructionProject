import sys
import os
import subprocess

# Define the paths
tests_dir = "../tests"
kplc_exe = "./kplc.exe"

# Files to test
examples = ["example1", "example2", "example4"]

for example in examples:
    kpl_file = os.path.join(tests_dir, f"{example}.kpl")
    ref_binary = os.path.join(tests_dir, example)
    out_binary = f"{example}_out"
    
    print(f"==========================================")
    print(f"Compiling {kpl_file}...")
    
    # Run compiler
    res = subprocess.run([kplc_exe, kpl_file, out_binary, "-dump"], capture_output=True, text=True)
    if res.returncode != 0:
        print(f"Error compiling {example}: {res.stderr}")
        continue
    
    print("Dump:")
    print(res.stdout)
    
    # Read and compare binaries
    if os.path.exists(ref_binary):
        with open(ref_binary, "rb") as f_ref:
            ref_bytes = f_ref.read()
        with open(out_binary, "rb") as f_out:
            out_bytes = f_out.read()
            
        if ref_bytes == out_bytes:
            print(f"SUCCESS: Binary for {example} matches reference exactly!")
        else:
            print(f"WARNING: Binary for {example} differs from reference.")
            print(f"Ref length: {len(ref_bytes)}, Out length: {len(out_bytes)}")
            
            # Print side-by-side
            import struct
            ref_insts = []
            out_insts = []
            
            # OP names matching opcodes in instructions.h
            op_names = [
                "OP_LA", "OP_LV", "OP_LC", "OP_LI", "OP_INT", "OP_DCT", "OP_J", "OP_FJ",
                "OP_HL", "OP_ST", "OP_CALL", "OP_EP", "OP_EF", "OP_RC", "OP_RI", "OP_WRC",
                "OP_WRI", "OP_WLN", "OP_AD", "OP_SB", "OP_ML", "OP_DV", "OP_NEG", "OP_CV",
                "OP_EQ", "OP_NE", "OP_GT", "OP_LT", "OP_GE", "OP_LE", "OP_BP"
            ]
            
            for idx in range(0, len(ref_bytes), 12):
                if idx + 12 <= len(ref_bytes):
                    op, p, q = struct.unpack("<iii", ref_bytes[idx:idx+12])
                    op_name = op_names[op] if op < len(op_names) else str(op)
                    ref_insts.append(f"{op_name} {p},{q}")
            for idx in range(0, len(out_bytes), 12):
                if idx + 12 <= len(out_bytes):
                    op, p, q = struct.unpack("<iii", out_bytes[idx:idx+12])
                    op_name = op_names[op] if op < len(op_names) else str(op)
                    out_insts.append(f"{op_name} {p},{q}")
            
            print(f"{'INDEX':<6} | {'REFERENCE':<20} | {'OUTPUT':<20}")
            print("-" * 53)
            max_len = max(len(ref_insts), len(out_insts))
            for i in range(max_len):
                ref_str = ref_insts[i] if i < len(ref_insts) else ""
                out_str = out_insts[i] if i < len(out_insts) else ""
                print(f"{i:<6} | {ref_str:<20} | {out_str:<20}")
    else:
        print(f"Reference file {ref_binary} not found.")
