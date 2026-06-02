echo "Day la file test gui tu Nha den Cong ty" > file_nhap.txt
make receiver PORT=9999
./bin/sender file_nhap.txt 127.0.0.1 9999
