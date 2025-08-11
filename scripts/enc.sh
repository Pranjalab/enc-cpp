#!/bin/bash

enc() {
    # Call the enc binary with all arguments
    command enc "$@"

    # If the user ran "enc logout" and it succeeded, restore prompt and clear PS1_ORIG immediately
    if [[ "$1" == "logout" ]] && [[ $? -eq 0 ]]; then
        if [ -n "$PS1_ORIG" ]; then
            PS1="$PS1_ORIG"
        fi
        unset PS1_ORIG
        return
    fi

    # Update the prompt after executing the command
    local context=$(command enc prompt 2>/dev/null)
    if [ -n "$context" ]; then
        # Strip existing [enc] or [project] tags from PS1_ORIG or current PS1, and remove any leading spaces
        local base_prompt="${PS1_ORIG:-$PS1}"
        base_prompt="$(echo "$base_prompt" | sed -E 's/^\[(enc|project)\] ?//; s/^\s+//')"
        PS1="[$context] $base_prompt"
    else
        # Save original PS1 if not already saved to prevent stale values
        if [ -z "$PS1_ORIG" ]; then
            PS1_ORIG="$PS1"
            export PS1_ORIG
        fi
        PS1="$PS1_ORIG"
    fi
}
