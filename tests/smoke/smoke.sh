#!/bin/sh
# Runs the real program from a POSIX shell, on a temporary list.
#
#   sh tests/smoke/smoke.sh build/catalist

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
program=$1
CATALIST_CSV=$work/catalist.csv
export CATALIST_CSV
failures=0

fail() {
	echo "FAIL: $1" >&2
	failures=$((failures + 1))
}

menu() {
	printf "$1" | "$program"
}

has() {
	case "$2" in
	*"$3"*) ;;
	*) fail "$1: no '$3'" ;;
	esac
}

"$program" ls >/dev/null 2>"$work/err"
[ "$?" -eq 2 ] || fail "an argument is refused"
grep -q 'takes no arguments' "$work/err" || fail "an argument: no note"

shown=$(menu '0\n')
[ "$?" -eq 0 ] || fail "exit code"
has "first run" "$shown" "Import & Export"
has "first run" "$shown" "Goodbye!"
[ ! -e "$work/catalist.csv" ] || fail "looking wrote a file"

shown=$(menu '1\n6\nFullmetal Alchemist\n51\n1\n\n0\n0\n')
has "add" "$shown" "Fullmetal Alchemist added as Plan to Watch."
head -n 1 "$work/catalist.csv" | grep -q '^id,type,title,' || fail "csv header"
grep -q '^1,anime,Fullmetal Alchemist,,planned,0,0,51,' "$work/catalist.csv" || fail "csv row"

menu '1\n6\nOdd Taxi\n13\n1\n\n0\n0\n' >/dev/null
shown=$(menu '1\n2\ntaxi\n1\n1\n1\n\n0\n0\n0\n')
has "count" "$shown" "progress 0 -> 1/13"
shown=$(menu '0\n')
has "reopened" "$shown" "2 anime"
has "reopened" "$shown" "1 in progress"
grep -q ',Odd Taxi,,watching,0,1,' "$work/catalist.csv" || fail "count reached the file"

printf '%s' '<myanimelist><anime><series_animedb_id>44265</series_animedb_id><series_title>Odd Taxi</series_title><series_episodes>13</series_episodes><my_watched_episodes>1</my_watched_episodes><my_status>Watching</my_status></anime></myanimelist>' >"$work/mal.xml"
shown=$(menu "3\n1\n$work/mal.xml\ny\n\n0\n0\n")
has "import" "$shown" "1 titles, 0 added"
grep -q ',Odd Taxi,.*,44265,$' "$work/catalist.csv" || fail "the import gave the id to the title added by hand"

shown=$(menu "3\n3\n$work/anime.xml\n\n0\n0\n")
has "export" "$shown" "Saved $work/anime.xml."
has "export" "$shown" "1 without a MyAnimeList id left out."
rm "$work/catalist.csv"
shown=$(menu "3\n1\n$work/anime.xml\n\n0\n0\n")
has "import again" "$shown" "1 titles, 1 added"

printf 'damaged\n' >"$work/catalist.csv"
menu '0\n' >/dev/null 2>"$work/err"
[ "$?" -eq 1 ] || fail "a damaged file stops the program"
[ "$(cat "$work/catalist.csv")" = "damaged" ] || fail "a damaged file was overwritten"

if [ "$failures" -gt 0 ]; then
	echo "$0: $failures failed" >&2
	exit 1
fi
