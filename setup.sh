#!/bin/bash

###############################################################################
# Custom Linux Shell - Complete Setup and Build Script
# This script checks dependencies, builds the project, and runs tests
###############################################################################

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Print colored message
print_msg() {
    local color=$1
    local msg=$2
    echo -e "${color}${msg}${NC}"
}

print_header() {
    echo ""
    echo "╔══════════════════════════════════════════════════════════╗"
    echo "║      Custom Linux Shell - Setup & Build Script           ║"
    echo "╚══════════════════════════════════════════════════════════╝"
    echo ""
}

# Check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Check dependencies
check_dependencies() {
    print_msg "$BLUE" "Checking dependencies..."
    
    local all_ok=true
    
    # Check GCC
    if command_exists gcc; then
        print_msg "$GREEN" "✓ GCC found: $(gcc --version | head -1)"
    else
        print_msg "$RED" "✗ GCC not found"
        print_msg "$YELLOW" "  Install with: sudo apt-get install build-essential"
        all_ok=false
    fi
    
    # Check Make
    if command_exists make; then
        print_msg "$GREEN" "✓ Make found: $(make --version | head -1)"
    else
        print_msg "$RED" "✗ Make not found"
        print_msg "$YELLOW" "  Install with: sudo apt-get install make"
        all_ok=false
    fi
    
    # Check readline library
    if ldconfig -p | grep -q libreadline; then
        print_msg "$GREEN" "✓ Readline library found"
    else
        print_msg "$RED" "✗ Readline library not found"
        print_msg "$YELLOW" "  Install with: sudo apt-get install libreadline-dev"
        all_ok=false
    fi
    
    # Check optional tools
    if command_exists valgrind; then
        print_msg "$GREEN" "✓ Valgrind found (optional)"
    else
        print_msg "$YELLOW" "⚠ Valgrind not found (optional for memory checking)"
        print_msg "$YELLOW" "  Install with: sudo apt-get install valgrind"
    fi
    
    if command_exists gdb; then
        print_msg "$GREEN" "✓ GDB found (optional)"
    else
        print_msg "$YELLOW" "⚠ GDB not found (optional for debugging)"
        print_msg "$YELLOW" "  Install with: sudo apt-get install gdb"
    fi
    
    echo ""
    
    if [ "$all_ok" = false ]; then
        print_msg "$RED" "✗ Some required dependencies are missing!"
        print_msg "$YELLOW" "Run the following command to install all dependencies:"
        print_msg "$YELLOW" "  sudo apt-get update && sudo apt-get install build-essential libreadline-dev"
        return 1
    else
        print_msg "$GREEN" "✓ All required dependencies are installed!"
        return 0
    fi
}

# Build the project
build_project() {
    print_msg "$BLUE" "Building project..."
    
    if make clean > /dev/null 2>&1; then
        print_msg "$GREEN" "✓ Cleaned previous build"
    fi
    
    if make all; then
        print_msg "$GREEN" "✓ Build successful!"
        return 0
    else
        print_msg "$RED" "✗ Build failed!"
        return 1
    fi
}

# Run tests
run_tests() {
    print_msg "$BLUE" "Running tests..."
    
    if [ -x "./tests/run_all_tests.sh" ]; then
        ./tests/run_all_tests.sh
        return $?
    else
        print_msg "$YELLOW" "⚠ Test script not found or not executable"
        return 0
    fi
}

# Memory check with valgrind
memory_check() {
    if ! command_exists valgrind; then
        print_msg "$YELLOW" "⚠ Valgrind not found, skipping memory check"
        return 0
    fi
    
    print_msg "$BLUE" "Running memory leak check..."
    
    if make valgrind; then
        print_msg "$GREEN" "✓ Memory check complete (see valgrind_report.txt)"
        return 0
    else
        print_msg "$YELLOW" "⚠ Memory check encountered issues"
        return 1
    fi
}

# Display usage
usage() {
    echo "Usage: $0 [options]"
    echo ""
    echo "Options:"
    echo "  --check-only    Only check dependencies, don't build"
    echo "  --no-tests      Build but don't run tests"
    echo "  --valgrind      Run memory leak detection"
    echo "  --install       Install to /usr/local/bin"
    echo "  --help          Show this help message"
    echo ""
    echo "Examples:"
    echo "  $0              # Full setup: check, build, and test"
    echo "  $0 --check-only # Just check dependencies"
    echo "  $0 --valgrind   # Build and run memory check"
    echo "  $0 --install    # Build and install system-wide"
}

# Main execution
main() {
    local check_only=false
    local no_tests=false
    local run_valgrind=false
    local do_install=false
    
    # Parse arguments
    while [[ $# -gt 0 ]]; do
        case $1 in
            --check-only)
                check_only=true
                shift
                ;;
            --no-tests)
                no_tests=true
                shift
                ;;
            --valgrind)
                run_valgrind=true
                shift
                ;;
            --install)
                do_install=true
                shift
                ;;
            --help|-h)
                usage
                exit 0
                ;;
            *)
                echo "Unknown option: $1"
                usage
                exit 1
                ;;
        esac
    done
    
    print_header
    
    # Step 1: Check dependencies
    if ! check_dependencies; then
        exit 1
    fi
    
    if [ "$check_only" = true ]; then
        print_msg "$GREEN" "Dependency check complete!"
        exit 0
    fi
    
    # Step 2: Build project
    if ! build_project; then
        exit 1
    fi
    
    # Step 3: Run tests
    if [ "$no_tests" = false ]; then
        echo ""
        run_tests
    fi
    
    # Step 4: Memory check (if requested)
    if [ "$run_valgrind" = true ]; then
        echo ""
        memory_check
    fi
    
    # Step 5: Install (if requested)
    if [ "$do_install" = true ]; then
        echo ""
        print_msg "$BLUE" "Installing myshell..."
        if make install; then
            print_msg "$GREEN" "✓ Installation successful!"
        else
            print_msg "$RED" "✗ Installation failed!"
            exit 1
        fi
    fi
    
    # Success message
    echo ""
    echo "╔══════════════════════════════════════════════════════════╗"
    echo "║                   Setup Complete! ✓                       ║"
    echo "╚══════════════════════════════════════════════════════════╝"
    echo ""
    print_msg "$GREEN" "Your custom shell is ready to use!"
    echo ""
    print_msg "$BLUE" "To run the shell:"
    print_msg "$YELLOW" "  ./build/myshell"
    echo ""
    print_msg "$BLUE" "For more information:"
    print_msg "$YELLOW" "  cat README.md              # Project overview"
    print_msg "$YELLOW" "  cat USER_MANUAL.md         # User guide"
    print_msg "$YELLOW" "  cat DESIGN_DOCUMENT.md     # Technical details"
    print_msg "$YELLOW" "  cat TESTING_REPORT.md      # Test results"
    echo ""
    print_msg "$GREEN" "Happy shell hacking! 🚀"
    echo ""
}

# Run main function
main "$@"
