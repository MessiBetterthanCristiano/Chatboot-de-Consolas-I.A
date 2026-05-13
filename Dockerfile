FROM cpp-base

WORKDIR /usr/src/app

COPY . .

RUN mkdir -p build && cd build && cmake .. && make

CMD ["./build/mi_programa", "--db-host=db", "--db-user=usuario", "--db-pass=usuariopass", "--db-name=curso_cpp"]
