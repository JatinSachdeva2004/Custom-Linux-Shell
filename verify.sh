#!/bin/bash

echo "╔══════════════════════════════════════════════════════════╗"
echo "║     Custom Linux Shell - System Verification            ║"
echo "╚══════════════════════════════════════════════════════════╝"
echo ""

# Colors
GREEN='\033[0;32m'
RED='\033[0;31m'
BLUE='\033[0;34m'
NC='\033[0m'

# Check functions
check_pass() {
    echo -e "${GREEN}✓ PASS${NC} - $1"
}

check_fail() {
    echo -e "${RED}✗ FAIL${NC} - $1"
}

echo "Running system checks..."
echo ""

# 1. Check GCC
if command -v gcc &> /dev/null; then
    check_pass "GCC compiler installed ($(gcc --version | head -1))"
else
    check_fail "GCC compiler not found"
fi

# 2. Check Make
if command -v make &> /dev/null; then
    check_pass "Make utility installed ($(make --version | head -1))"
else
    check_fail "Make utility not found"
fi

# 3. Check readline library
if ldconfig -p | grep -q readline; then
    check_pass "Readline library installed"
else
    check_fail "Readline library not found"
fi

# 4. Check source files
src_count=$(ls src/*.c 2>/dev/null | wc -l)
if [ "$src_count" -ge 5 ]; then
    check_pass "Source files present ($src_count files)"
else
    check_fail "Source files missing"
fi

# 5. Check header files
hdr_count=$(ls include/*.h 2>/dev/null | wc -l)
if [ "$hdr_count" -ge 5 ]; then
    check_pass "Header files present ($hdr_count files)"
else
    check_fail "Header files missing"
fi

# 6. Check if shell is built
if [ -f "build/myshell" ]; then
    check_pass "Shell executable exists ($(ls -lh build/myshell | awk '{print $5}'))"
else
    check_fail "Shell executable not found - run 'make' to build"
    exit 1
fi

# 7. Check if executable is runnable
if [ -x "build/myshell" ]; then
    check_pass "Shell is executable"
else
    check_fail "Shell not executable"
fi

# 8. Test basic execution
echo "" | ./build/myshell -c "exit 0" 2>/dev/null
if [ $? -eq 0 ]; then
    check_pass "Shell can execute and exit properly"
else
    check_fail "Shell execution test failed"
fi

# 9. Check Makefile
if [ -f "Makefile" ]; then
    check_pass "Makefile present"
else
    check_fail "Makefile not found"
fi

# 10. Check documentation
doc_count=0
[ -f "README.md" ] && ((doc_count++))
[ -f "DESIGN_DOCUMENT.md" ] && ((doc_count++))
[ -f "USER_MANUAL.md" ] && ((doc_count++))
[ -f "TESTING_REPORT.md" ] && ((doc_count++))

if [ "$doc_count" -ge 3 ]; then
    check_pass "Documentation files present ($doc_count files)"
else
    check_fail "Documentation incomplete"
fi

echo ""
echo "══════════════════════════════════════════════════════════"
echo ""
echo -e "${BLUE}SUMMARY:${NC}"
echo "  • Project directory: $(pwd)"
echo "  • Shell executable: build/myshell"
echo "  • Source code: $src_count C files, $hdr_count headers"
echo "  • Documentation: $doc_count markdown files"
echo ""
echo "══════════════════════════════════════════════════════════"
echo ""
echo -e "${GREEN}✓ System verification COMPLETE!${NC}"
echo ""
echo "To start the shell, run:"
echo -e "  ${BLUE}./build/myshell${NC}"
echo ""
echo "To run tests, run:"
echo -e "  ${BLUE}make test${NC}"
echo ""
