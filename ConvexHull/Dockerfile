FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y apache2 make g++ python3 && \
    rm -rf /var/lib/apt/lists/*

RUN ln -s /etc/apache2/mods-available/cgid.conf /etc/apache2/mods-enabled
RUN ln -s /etc/apache2/mods-available/cgid.load /etc/apache2/mods-enabled

EXPOSE 80

CMD ["/bin/bash", "/usr/src/app/run.sh"]
