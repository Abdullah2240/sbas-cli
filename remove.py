import sys

def main():
    if len(sys.argv) < 2:
        print("Usage: python rinexHexToBinary.py \"<hex string>\"")
        sys.exit(1)
    input_str = sys.argv[1]
    # Remove spaces and newlines
    cleaned = input_str.replace(' ', '').replace('\n', '').replace('\r', '')
    print(cleaned)

if __name__ == "__main__":
    main()

    