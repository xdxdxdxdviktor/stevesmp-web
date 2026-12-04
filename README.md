# Steve SMP – web

3D web pro česko-slovenský Minecraft server Steve SMP. Celá stránka je jeden kostičkový svět, kterým při scrollování letíš ze spawnu až k portálu nad lávou.

## Spuštění

```bash
python3 -m http.server 4173 --directory web
```

Pak otevři http://localhost:4173. Web nepotřebuje instalaci ani build, složka `web/` se dá nahrát na jakýkoli hosting.

## Kde co upravit

| Co | Kde |
| --- | --- |
| Texty, novinky a odkazy | `web/index.html` |
| Jména a role týmu | `TEAM` v `web/main.js` |
| Tipy v adventním kalendáři | `TIPS` v `web/main.js` |
| Postavy a předměty | `web/models.js` |
| Barvy a rozložení | `web/style.css` |
| 3D svět a světlo | `art/bake.cpp` |

Po změně světa ho znovu vygeneruj:

```bash
cd art && clang++ -O3 -ffast-math -std=c++20 -w bake.cpp -o bake && ./bake 150
```

## Co zbývá doplnit

- logo, skiny a role týmu
- odkazy na shop a Discord
- ověřit port pro Bedrock (teď 19132)

Neoficiální server. Není schválený ani spojený s Mojangem nebo Microsoftem.
