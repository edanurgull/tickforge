# TickForge commands

## Start of day
cd ~/tickforge                     # go to the project
pwd                                # check where I am
git log --oneline                  # recent commits
git status                         # what changed?
cmake --build build                # build
ctest --test-dir build             # run tests
docker ps                          # is Docker running? (if not: open -a Docker)
docker compose up -d               # start the database

## Database
docker exec tickforge-db psql -U postgres -c "SELECT * FROM trades;"
docker exec -it tickforge-db psql -U postgres     # interactive psql (\q to quit)

Layers (outside -> inside):
container (tickforge-db) -> program (psql, user postgres) -> table (trades) -> rows

## End of day
docker compose down                # stop the database (data stays in the volume)
# never: docker compose down -v    (deletes the data!)