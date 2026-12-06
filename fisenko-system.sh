#!/usr/bin/env bash
# Show system accounts and processes on GNU/Linux.
set -o pipefail

show_users() {
    if ! getent passwd | cut -d: -f1,6 | LC_ALL=C sort -t: -k1,1 | tr ':' '\t'; then
        printf 'Unable to list users.\n' >&2
        return 1
    fi
}

show_processes() {
    if ! ps -eo pid,user,comm --sort=pid; then
        printf 'Unable to list processes.\n' >&2
        return 1
    fi
}

show_help() {
    cat <<'HELP'
Usage: fisenko-system.sh [OPTIONS]
  -u, --users         List users and home directories by login.
  -p, --processes     List running processes by numeric PID.
  -h, --help          Show this help and skip user/process listing.
  -l, --log PATH      Write standard output to PATH (overwrite).
  -e, --errors PATH   Write standard error to PATH (overwrite).
HELP
}

check_path() {
    local path=$1 parent
    if [[ -z $path || $path == */ ]]; then
        printf 'Expected a file path: %q\n' "$path" >&2
        return 1
    fi
    parent=$(dirname -- "$path") || return 1
    if [[ ! -d $parent || ! -x $parent ]]; then
        printf 'Cannot access directory: %q\n' "$parent" >&2
        return 1
    fi
    if [[ -e $path || -L $path ]]; then
        if [[ ! -f $path || ! -w $path ]]; then
            printf 'Not a writable regular file: %q\n' "$path" >&2
            return 1
        fi
    elif [[ ! -w $parent ]]; then
        printf 'Directory is not writable: %q\n' "$parent" >&2
        return 1
    fi
}

redirect_log() {
    check_path "$1" || return 1
    if ! { exec 3>"$1"; } 2>/dev/null; then
        printf 'Cannot open output file: %q\n' "$1" >&2
        return 1
    fi
    exec 1>&3 3>&-
}

redirect_errors() {
    check_path "$1" || return 1
    if ! { exec 3>"$1"; } 2>/dev/null; then
        printf 'Cannot open error file: %q\n' "$1" >&2
        return 1
    fi
    exec 2>&3 3>&-
}

main() {
    local parsed users=0 processes=0 help=0 status=0
    local output errors output_real errors_real
    parsed=$(env -u GETOPT_COMPATIBLE getopt -n "${0##*/}" -o uphl:e: \
        --long users,processes,help,log:,errors: -- "$@") || return 2
    # GNU getopt shell-quotes every argument for this reconstruction.
    eval "set -- $parsed"
    while [[ $1 != -- ]]; do
        case $1 in
            -u|--users) users=1 ;;
            -p|--processes) processes=1 ;;
            -h|--help) help=1 ;;
            -l|--log) output=$2; shift ;;
            -e|--errors) errors=$2; shift ;;
        esac
        shift
    done
    shift

    if [[ ${output+x} && ${errors+x} && -n $output && -n $errors ]]; then
        output_real=$(realpath -m -- "$output") || return 1
        errors_real=$(realpath -m -- "$errors") || return 1
        if [[ $output_real == "$errors_real" || $output -ef $errors ]]; then
            printf 'Output and error paths must be different files.\n' >&2
            return 1
        fi
    fi
    if [[ ${errors+x} ]]; then
        redirect_errors "$errors" || return 1
    fi
    if (($#)); then
        printf 'Unexpected argument: %q\n' "$1" >&2
        return 2
    fi
    if ((!help && !users && !processes)); then
        printf 'Select --users, --processes or --help.\n' >&2
        return 2
    fi
    if [[ ${output+x} ]]; then
        redirect_log "$output" || return 1
    fi
    if ((help)); then
        show_help
        return
    fi
    if ((users)); then
        show_users || status=1
    fi
    if ((processes)); then
        show_processes || status=1
    fi
    return "$status"
}

main "$@"
