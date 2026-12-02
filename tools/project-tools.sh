#!/usr/bin/env bash
# Local-only Git helper. No network, database, or server changes.
set -u
set -o pipefail
# Git Bash launched directly from Explorer may not have its Unix tools on PATH.
case "$OSTYPE" in msys*|cygwin*) export PATH="/mingw64/bin:/usr/bin:$PATH" ;; esac
root=$(git rev-parse --show-toplevel 2>/dev/null) || { echo 'No Git repository found.'; exit 1; }
cd "$root" || exit 1
[[ -f gamemodes/aiworld.pwn && -f PROJECT_CONTEXT.md ]] || { echo 'Not the AIWorld repository.'; exit 1; }

# Best-effort checks, not a substitute for reviewing source before sharing.
allowed_path() {
    case "$1" in
        .gitignore|.gitattributes|README.txt|PROJECT_CONTEXT.md|CHANGELOG.md|ROADMAP.md|AIWorld_Tools.bat|Export_Source.bat|tools/project-tools.sh|database/aiworld.sql|database/upgrade_existing.sql|database/migrations/*.sql) return 0 ;;
        gamemodes/aiworld/core/settings.inc) return 1 ;;
        gamemodes/*.pwn|gamemodes/*.inc) return 0 ;;
        *) return 1 ;;
    esac
}
check_content() {
    local path=$1 file=$2
    # Never print matching records or password hashes.
    if grep -I -q -E '\$2[abxy]\$[0-9]{2}\$[./A-Za-z0-9]{53}' "$file"; then
        echo "Blocked: possible bcrypt password hash in $path"; return 1
    fi
    if [[ "$path" == *.sql ]]; then
        # Flatten newlines so common multiline SQL exports are detected too.
        local data
        data=$(tr '\r\n' '  ' < "$file") || return 1
        if [[ "$path" == database/aiworld.sql ]] && printf '%s\n' "$data" | grep -iE '(INSERT|REPLACE)[[:space:]]+(IGNORE[[:space:]]+)?INTO[[:space:]]+' >/dev/null; then
            echo 'Blocked: database/aiworld.sql must be schema-only.'; return 1
        fi
        if printf '%s\n' "$data" | grep -iE '(INSERT|REPLACE)[[:space:]]+(IGNORE[[:space:]]+)?INTO[[:space:]]+(`?[[:alnum:]_]+`?\.)?`?(accounts|characters|account_login_attempts|account_registration_attempts|account_bans|admin_actions)`?([[:space:](]|$)' >/dev/null; then
            echo "Blocked: possible live player or authentication records in $path"; return 1
        fi
    fi
    return 0
}
check_tree() (
    local mode=$1 path tmp listing
    tmp=$(mktemp) || exit 1
    listing=$(mktemp) || { rm -f "$tmp"; exit 1; }
    trap 'rm -f "$tmp" "$listing"' EXIT
    case "$mode" in
        working) git ls-files -z --cached --others --exclude-standard > "$listing" || exit 1 ;;
        index) git ls-files -z > "$listing" || exit 1 ;;
        HEAD) git ls-tree -r -z --name-only HEAD > "$listing" || exit 1 ;;
        *) exit 1 ;;
    esac
    while IFS= read -r -d '' path; do
        if [[ "$mode" == working && ! -e "$path" ]]; then continue; fi
        if ! allowed_path "$path"; then echo "Blocked: unexpected tracked file $path"; exit 1; fi
        case "$mode" in
            working) [[ -f "$path" && ! -L "$path" ]] || exit 1; check_content "$path" "$path" || exit 1 ;;
            index) git show ":$path" > "$tmp" || exit 1; check_content "$path" "$tmp" || exit 1 ;;
            HEAD) git show "HEAD:$path" > "$tmp" || exit 1; check_content "$path" "$tmp" || exit 1 ;;
        esac
    done < "$listing"
    if [[ "$mode" == working ]]; then
        [[ -f database/aiworld.sql && -f gamemodes/aiworld.pwn ]] || { echo 'Required source/schema missing.'; exit 1; }
    elif [[ "$mode" == index ]]; then
        git cat-file -e :database/aiworld.sql && git cat-file -e :gamemodes/aiworld.pwn || exit 1
    else
        git cat-file -e HEAD:database/aiworld.sql && git cat-file -e HEAD:gamemodes/aiworld.pwn || exit 1
    fi
)

export_source() {
    local changes commit temp
    changes=$(git status --porcelain --untracked-files=normal) || return 1
    if [[ -n "$changes" ]]; then
        echo 'Export stopped: there are unsaved Git changes.'
        printf '%s\n' "$changes"
        echo 'Compile/test, then use option 1 to save your changes before exporting.'
        return 1
    fi
    check_tree HEAD || return 1
    commit=$(git rev-parse HEAD) || return 1
    temp=$(mktemp ../.AIWorld_Source.XXXXXX) || return 1
    if ! git archive --format=zip --output="$temp" "$commit"; then rm -f "$temp"; return 1; fi
    if ! mv -f -- "$temp" ../AIWorld_Source.zip; then rm -f "$temp"; return 1; fi
    echo "Exported: $(git rev-parse --show-toplevel)/../AIWorld_Source.zip"
    echo "Commit: ${commit:0:12}"
    echo 'Only committed source, schema and documentation are included. No .git history.'
}

save_source() {
    local changes answer message
    changes=$(git status --porcelain --untracked-files=normal) || return 1
    if [[ -z "$changes" ]]; then echo 'No changes to save.'; return 0; fi
    printf '\nChanges to save:\n%s\n\n' "$changes"
    echo 'First compile and test the changes. Update PROJECT_CONTEXT.md and CHANGELOG.md if behavior changed.'
    read -r -p 'Save all listed changes? Type YES to continue: ' answer || return 1
    [[ "$answer" == YES ]] || { echo 'Cancelled. Nothing committed.'; return 1; }
    read -r -p 'Describe your change: ' message || return 1
    [[ -n "${message//[[:space:]]/}" ]] || { echo 'A description is required.'; return 1; }
    check_tree working || return 1
    git add -A || return 1
    check_tree index || { echo 'Commit stopped. Review staged files with git status.'; return 1; }
    git diff --cached --stat || return 1
    git commit -m "$message" || return 1
    echo 'Saved successfully. Your previous versions remain in Git history.'
}

show_status() { git status --short --branch && git --no-pager log -1 --oneline; }
show_history() { git --no-pager log -15 --oneline --decorate && git tag --list; }

case "${1:-menu}" in
    export) export_source; exit $? ;;
    audit) check_tree working && check_tree index && check_tree HEAD; exit $? ;;
    menu) ;;
    *) echo 'Unknown command.'; exit 1 ;;
esac
while true; do
    printf '\n========================================\n AIWORLD - PROJECT TOOLS\n========================================\n'
    show_status || exit 1
    printf '\n1. Save tested changes and create source ZIP\n2. Export source ZIP (no changes)\n3. View project status\n4. View version history\n5. Exit\n\n'
    read -r -p 'Choose 1-5: ' choice || exit 0
    case "$choice" in
        1) if save_source; then export_source || echo 'Export stopped; see above.'; fi ;;
        2) export_source || echo 'Export stopped; see above.' ;;
        3) git status ;;
        4) show_history ;;
        5) exit 0 ;;
        *) echo 'Choose a number from 1 to 5.' ;;
    esac
done
