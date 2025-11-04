#!/bin/bash
if scp ./src/cat/s21_cat ./src/grep/s21_grep krabappk@192.10.10.2:~/ ; then
    ssh krabappk@192.10.10.2 "sudo mv s21_cat s21_grep /usr/local/bin"
    exit 0
fi