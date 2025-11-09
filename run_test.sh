#!/bin/bash

# Test automatisé d'ajout de livre

cd /Users/admin/DevProjects/LibC-Project

echo "=== TEST AUTOMATIQUE D'AJOUT DE LIVRE ==="
echo ""
echo "Compilation..."
gcc -o test_ajout test_ajout.c data.c utils.c -Wall -Wextra 2>&1 | grep -E "(error|warning)" || echo "✅ Compilation OK"

echo ""
echo "Lancement du test avec simulation de saisie..."
echo "200" > /tmp/test_input.txt
echo "Mon Livre Test" >> /tmp/test_input.txt
echo "7" >> /tmp/test_input.txt

./test_ajout < /tmp/test_input.txt

echo ""
echo "=== FIN DU TEST ==="
rm /tmp/test_input.txt
