#!/bin/bash

# Compilation des programmes
echo "=== Compilation ==="
make clean && make all
if [ $? -ne 0 ]; then
    echo "✗ Erreur de compilation"
    exit 1
fi
echo "✓ Compilation réussie"
echo ""

echo "=== Tests du lexer ==="
./lexer test/lexer/test_lexical.txt > actual_results.txt
diff -u test/lexer/expected_results.txt actual_results.txt > diff_output.txt

if [ $? -eq 0 ]; then
    echo "✓ Tous les tests lexer ont réussi!"
else
    echo "✗ Différences trouvées dans les tests lexer. Voir diff_output.txt"
    cat diff_output.txt
fi

echo ""
echo "=== Tests du parser (syntaxe correcte) ===" 
PASS=0
FAIL=0
for f in ./test/bison/*.jura; do 
    printf "%-40s" "$f:"
    result=$(./parser "$f" 2>&1 | head -1)
    echo "$result"
    if [[ "$result" == "Parse OK" ]]; then
        ((PASS++))
    else
        ((FAIL++))
    fi
done
echo "Résumé: $PASS réussites, $FAIL échecs"

echo ""
echo "=== Tests du parser (détection d'erreurs) ===" 
DETECTED=0
NOT_DETECTED=0
for f in ./test/bison_errors/*.jura; do 
    printf "%-50s" "$f:"
    result=$(./parser "$f" 2>&1)
    if [[ "$result" == *"Parse FAILED"* ]] || [[ "$result" == *"error"* ]] || [[ "$result" == *"Error"* ]]; then
        echo "✓ Erreur détectée"
        ((DETECTED++))
    else
        echo "✗ Erreur NON détectée"
        ((NOT_DETECTED++))
    fi
done
echo "Résumé: $DETECTED erreurs détectées, $NOT_DETECTED non détectées"