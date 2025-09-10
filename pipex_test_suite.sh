#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test counters
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Your pipex executable
PIPEX="./pipex"

echo -e "${BLUE}=== SUITE DE TESTS PIPEX ===${NC}\n"

# Function to run a test
run_test() {
    local test_name="$1"
    local expected_result="$2"  # "pass" or "fail"
    shift 2
    local command=("$@")
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    echo -e "${YELLOW}Test $TOTAL_TESTS: $test_name${NC}"
    echo "Command: ${command[*]}"
    
    # Run the command and capture exit code
    "${command[@]}" > /dev/null 2>&1
    local exit_code=$?
    
    if [[ "$expected_result" == "pass" && $exit_code -eq 0 ]] || [[ "$expected_result" == "fail" && $exit_code -ne 0 ]]; then
        echo -e "${GREEN}✓ PASSED${NC}\n"
        PASSED_TESTS=$((PASSED_TESTS + 1))
    else
        echo -e "${RED}✗ FAILED (exit code: $exit_code)${NC}\n"
        FAILED_TESTS=$((FAILED_TESTS + 1))
    fi
}

# Function to compare output
compare_output() {
    local test_name="$1"
    local pipex_cmd="$2"
    local shell_cmd="$3"
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    echo -e "${YELLOW}Test $TOTAL_TESTS: $test_name${NC}"
    echo "Pipex: $pipex_cmd"
    echo "Shell: $shell_cmd"
    
    # Create temporary files
    local pipex_output=$(mktemp)
    local shell_output=$(mktemp)
    
    # Run both commands
    eval "$pipex_cmd" > "$pipex_output" 2>&1
    local pipex_exit=$?
    eval "$shell_cmd" > "$shell_output" 2>&1
    local shell_exit=$?
    
    # Compare outputs
    if diff "$pipex_output" "$shell_output" > /dev/null && [[ $pipex_exit -eq $shell_exit ]]; then
        echo -e "${GREEN}✓ PASSED${NC}\n"
        PASSED_TESTS=$((PASSED_TESTS + 1))
    else
        echo -e "${RED}✗ FAILED${NC}"
        echo "Output differences:"
        diff "$pipex_output" "$shell_output"
        echo -e "Exit codes - Pipex: $pipex_exit, Shell: $shell_exit\n"
        FAILED_TESTS=$((FAILED_TESTS + 1))
    fi
    
    rm -f "$pipex_output" "$shell_output"
}

# Setup test files
setup_test_files() {
    echo -e "${BLUE}Setting up test files...${NC}\n"
    
    # Create test files
    echo "Hello World" > infile.txt
    echo "Line 1\nLine 2\nLine 3\nHello\nWorld\nTest" > multi_line.txt
    echo "a b c d e f g h i j k l m n o p q r s t u v w x y z" > alphabet.txt
    echo "" > empty_file.txt
    echo -e "Numbers:\n1\n2\n3\n4\n5" > numbers.txt
    
    # Create files with different permissions
    echo "No read permission" > no_read.txt
    chmod 000 no_read.txt
    
    echo "No write permission" > no_write.txt
    chmod 444 no_write.txt
    
    # Create a directory instead of file
    mkdir -p test_directory
    
    # Create a very large file
    yes "Large file content" | head -1000 > large_file.txt
}

# Cleanup function
cleanup_test_files() {
    echo -e "${BLUE}Cleaning up test files...${NC}\n"
    rm -f infile.txt multi_line.txt alphabet.txt empty_file.txt numbers.txt
    rm -f no_read.txt no_write.txt large_file.txt
    rm -f outfile.txt result.txt test_output.txt
    rm -rf test_directory
}

# Check if pipex exists
if [[ ! -f "$PIPEX" ]]; then
    echo -e "${RED}Error: pipex executable not found at $PIPEX${NC}"
    echo "Please compile your pipex first: make"
    exit 1
fi

# Setup
setup_test_files

echo -e "${BLUE}=== TESTS BASIQUES ===${NC}\n"

# Basic functionality tests
compare_output "Basic cat and grep" \
    "$PIPEX infile.txt 'cat' 'grep Hello' outfile.txt" \
    "< infile.txt cat | grep Hello > outfile.txt"

compare_output "Multiple word grep" \
    "$PIPEX multi_line.txt 'cat' 'grep Line' outfile.txt" \
    "< multi_line.txt cat | grep Line > outfile.txt"

compare_output "Word count" \
    "$PIPEX alphabet.txt 'cat' 'wc -w' outfile.txt" \
    "< alphabet.txt cat | wc -w > outfile.txt"

compare_output "Sort and uniq" \
    "$PIPEX numbers.txt 'cat' 'sort' outfile.txt" \
    "< numbers.txt cat | sort > outfile.txt"

echo -e "${BLUE}=== TESTS D'ERREURS - FICHIERS ===${NC}\n"

# File permission tests
run_test "Input file without read permission" "fail" \
    $PIPEX no_read.txt "cat" "grep test" outfile.txt

run_test "Input file is a directory" "fail" \
    $PIPEX test_directory "cat" "grep test" outfile.txt

run_test "Input file doesn't exist" "fail" \
    $PIPEX nonexistent.txt "cat" "grep test" outfile.txt

run_test "Output file in non-existent directory" "fail" \
    $PIPEX infile.txt "cat" "grep Hello" /nonexistent/outfile.txt

echo -e "${BLUE}=== TESTS D'ERREURS - COMMANDES ===${NC}\n"

# Command error tests
run_test "First command doesn't exist" "fail" \
    $PIPEX infile.txt "nonexistent_cmd" "grep Hello" outfile.txt

run_test "Second command doesn't exist" "fail" \
    $PIPEX infile.txt "cat" "nonexistent_cmd" outfile.txt

run_test "Both commands don't exist" "fail" \
    $PIPEX infile.txt "bad_cmd1" "bad_cmd2" outfile.txt

run_test "Command with invalid options" "fail" \
    $PIPEX infile.txt "ls" "grep --invalid-option Hello" outfile.txt

echo -e "${BLUE}=== TESTS D'ARGUMENTS ===${NC}\n"

# Argument tests
run_test "Too few arguments (3 args)" "fail" \
    $PIPEX infile.txt "cat" "grep"

run_test "Too few arguments (2 args)" "fail" \
    $PIPEX infile.txt "cat"

run_test "Too few arguments (1 arg)" "fail" \
    $PIPEX infile.txt

run_test "No arguments" "fail" \
    $PIPEX

run_test "Too many arguments" "fail" \
    $PIPEX infile.txt "cat" "grep Hello" outfile.txt extra_arg

echo -e "${BLUE}=== TESTS DE COMMANDES COMPLEXES ===${NC}\n"

# Complex command tests
compare_output "Command with multiple arguments" \
    "$PIPEX multi_line.txt 'cat' 'grep -n Line' outfile.txt" \
    "< multi_line.txt cat | grep -n Line > outfile.txt"

compare_output "Command with pipes in quotes" \
    "$PIPEX alphabet.txt 'cat' 'tr a-z A-Z' outfile.txt" \
    "< alphabet.txt cat | tr a-z A-Z > outfile.txt"

compare_output "Commands with spaces and options" \
    "$PIPEX multi_line.txt 'cat' 'grep -v Test' outfile.txt" \
    "< multi_line.txt cat | grep -v Test > outfile.txt"

compare_output "Command with multiple spaces" \
    "$PIPEX alphabet.txt 'cat' 'tr   a-z   A-Z' outfile.txt" \
    "< alphabet.txt cat | tr a-z A-Z > outfile.txt"

echo -e "${BLUE}=== TESTS DE CAS LIMITES ===${NC}\n"

# Edge case tests
compare_output "Empty input file" \
    "$PIPEX empty_file.txt 'cat' 'wc -l' outfile.txt" \
    "< empty_file.txt cat | wc -l > outfile.txt"

compare_output "Large file processing" \
    "$PIPEX large_file.txt 'head -10' 'tail -5' outfile.txt" \
    "< large_file.txt head -10 | tail -5 > outfile.txt"

compare_output "Command that produces no output" \
    "$PIPEX infile.txt 'cat' 'grep nonexistent' outfile.txt" \
    "< infile.txt cat | grep nonexistent > outfile.txt"

echo -e "${BLUE}=== TESTS DE COMMANDES SYSTÈME ===${NC}\n"

# System command tests
compare_output "Using ls command" \
    "$PIPEX /etc/passwd 'head -5' 'wc -l' outfile.txt" \
    "< /etc/passwd head -5 | wc -l > outfile.txt"

compare_output "Using cut command" \
    "$PIPEX /etc/passwd 'head -3' 'cut -d: -f1' outfile.txt" \
    "< /etc/passwd head -3 | cut -d: -f1 > outfile.txt"

echo -e "${BLUE}=== TESTS BONUS (HERE_DOC) ===${NC}\n"

# Test here_doc if implemented
if [[ -f "./pipex_bonus" ]]; then
    PIPEX_BONUS="./pipex_bonus"
    
    # Here_doc tests
    run_test "Here_doc basic test" "pass" \
        bash -c "echo -e 'line1\nline2\nEOF' | $PIPEX_BONUS here_doc EOF 'grep line' 'wc -l' outfile.txt"
    
    run_test "Here_doc with multiple pipes" "pass" \
        bash -c "echo -e 'test\ndata\nEND' | $PIPEX_BONUS here_doc END 'cat' 'grep test' 'wc -l' outfile.txt"
else
    echo "Bonus pipex not found, skipping here_doc tests"
fi

echo -e "${BLUE}=== RÉSULTATS DES TESTS ===${NC}\n"

echo -e "Total tests: $TOTAL_TESTS"
echo -e "${GREEN}Tests réussis: $PASSED_TESTS${NC}"
echo -e "${RED}Tests échoués: $FAILED_TESTS${NC}"

if [[ $FAILED_TESTS -eq 0 ]]; then
    echo -e "\n${GREEN}🎉 Tous les tests sont passés ! Excellent travail !${NC}"
else
    echo -e "\n${YELLOW}⚠️  Quelques tests ont échoué. Vérifiez votre implémentation.${NC}"
fi

echo -e "\n${BLUE}Pourcentage de réussite: $((PASSED_TESTS * 100 / TOTAL_TESTS))%${NC}"

# Cleanup
cleanup_test_files

exit $FAILED_TESTS