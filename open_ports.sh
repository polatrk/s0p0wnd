# python server
sudo iptables -I INPUT -p tcp -s 192.168.1.0/24 --dport 8000 -j ACCEPT
# reverse shell host
sudo iptables -I INPUT -p tcp -s 192.168.1.0/24 --dport 7777 -j ACCEPT
