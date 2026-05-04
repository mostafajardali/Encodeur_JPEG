#!/bin/bash

err=$(compare -metric RMSE "$1" "$2" "diff.png" 2>&1 | awk -F'[()]' '{print $2}')

echo "Erreur = $err"

if awk "BEGIN {exit !($err < 0.05)}"; then
    echo "BON"
else
    echo "PAS BON"
fi
