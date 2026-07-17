import subprocess
import os

def run_interpreter(input_commands):
    binary_name = './interpreter' if os.name != 'nt' else 'interpreter.exe'
    
    process = subprocess.Popen(
        [binary_name],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    
    input_data = "\n".join(input_commands) + "\nquit\n"
    stdout, stderr = process.communicate(input_data)
    
    lines = [line.replace("> ", "").strip() for line in stdout.split('\n')]
    clean_output = [line for line in lines if line]
    
    return clean_output, stderr.strip()

def test_interpreter():
    commands = [
        "5 + 3 * 2",
        "max(5, 2)",
        "min(3, 4)",
        "max(min(3 * 2, 2), 2)",
        "var a = max(min(3 * 2, 2), 2)",
        "a + 3"
    ]
    
    expected_outputs = [
        "11",
        "5",
        "3",
        "2",
        "5" 
    ]

    print("Running tests...")
    outputs, error = run_interpreter(commands)

    if error:
        print("Interpreter threw an error:")
        print(error)
        return

    passed = True
    for i, expected in enumerate(expected_outputs):
        if i >= len(outputs):
            print(f"Test failed! Missing output for expected: {expected}")
            passed = False
            break
            
        if outputs[i] != expected:
            print(f"Test failed at step {i+1}!")
            print(f"Expected: {expected}")
            print(f"Got: {outputs[i]}")
            passed = False
            break

    if passed:
        print("All tests passed successfully!")

if __name__ == "__main__":
    test_interpreter()