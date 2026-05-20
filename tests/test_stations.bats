setup() {
    load '../bats/bats-support/load'
    load '../bats/bats-assert/load'
    export WEATHERSTATS="./weatherstats"
}

# Tests for station database

@test "Station data file exists" {
  [ -f "data/stations_db.txt" ]
}

@test "Station data file is not empty" {
  [ -s "data/stations_db.txt" ]
}

@test "Station data contains major airports" {
  grep -q "YUL" data/stations_db.txt
  grep -q "YYZ" data/stations_db.txt
  grep -q "YVR" data/stations_db.txt
  grep -q "YYC" data/stations_db.txt
}

#@test "Can regenerate station data" {
#  cp data/stations_db.txt /tmp/stations_backup.txt
#  rm -f data/stations_db.txt
#  run ./fetch_stations.sh
#  [ "$status" -eq 0 ]
#  [ -f "data/stations_db.txt" ]
#  cp /tmp/stations_backup.txt data/stations_db.txt
#}

@test "Program recognizes YUL" {
  echo "YUL" > /tmp/test_station.txt
  echo "2026-01-15" >> /tmp/test_station.txt
  echo "00 -15.0" >> /tmp/test_station.txt
  run $WEATHERSTATS info < /tmp/test_station.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Montreal"* ]]
  [[ "$output" == *"QC"* ]]
}

@test "Program recognizes YYZ" {
  echo "YYZ" > /tmp/test_station.txt
  echo "2026-01-15" >> /tmp/test_station.txt
  echo "00 5.0" >> /tmp/test_station.txt
  run $WEATHERSTATS info < /tmp/test_station.txt
  [ "$status" -eq 0 ]
  [[ "$output" == *"Toronto"* ]]
}

@test "List command shows major provinces" {
  run $WEATHERSTATS list
  [ "$status" -eq 0 ]
  [[ "$output" == *"QC"* ]]
  [[ "$output" == *"ON"* ]]
  [[ "$output" == *"BC"* ]]
  [[ "$output" == *"AB"* ]]
}

@test "List command shows station count" {
  run $WEATHERSTATS list
  [ "$status" -eq 0 ]
  [[ "$output" =~ Total:.*[0-9]+ ]]
}

@test "Invalid station suggests alternatives" {
  run $WEATHERSTATS summary < examples/invalid/invalid-station-unknown.txt
  [ "$status" -eq 2 ]
  [[ "$output" == *"Did you mean"* ]]
}
