#!/bin/bash
 
echo "Hello Shell!"
echo "It's our 2nd experiment in operating system"
 
echo "OS INFO:"
cat /etc/os-release
 
echo "------------------------------------------------"
 
echo "Generic Name"
uname -r
 
echo "Version Name:"
uname -v
 
echo "------------------------------------------------"
 
echo "10 Processes in descending order:"
ps -eo pid,ppid,cmd,%mem,%cpu --sort=-%mem | head -10
 
echo "------------------------------------------------"
 
echo "Highest Memory Usage:"
ps -eo pid,ppid,cmd,%mem,%cpu --sort=-%mem | head -2
 
echo "------------------------------------------------"
 
echo "User Login and Name:"
whoami
logname
 
echo "------------------------------------------------"
 
echo "$SHELL"
pwd
 
echo "------------------------------------------------"