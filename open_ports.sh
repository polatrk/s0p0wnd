# python server
sudo iptables -I INPUT -p tcp -s 192.168.1.0/24 --dport 8000 -j ACCEPT
# reverse shell host
sudo iptables -I INPUT -p tcp -s 192.168.1.0/24 --dport 7777 -j ACCEPT

sudo iptables -I INPUT 1 -i vboxnet0 -s 192.168.56.101 -d 192.168.56.1 \
  -p tcp --dport 8000 -j ACCEPT

sudo iptables -I INPUT 1 -i vboxnet0 -s 192.168.56.101 -d 192.168.56.1 \
  -p tcp --dport 8000 -j ACCEPT

sudo iptables -I INPUT 1 -p tcp --dport 7777 -j ACCEPT
sudo iptables -I INPUT 1 -p udp --dport 7777 -j ACCEPT

sudo iptables -I INPUT 1 -p tcp --dport 8888 -j ACCEPT
sudo iptables -I INPUT 1 -p udp --dport 8888 -j ACCEPT