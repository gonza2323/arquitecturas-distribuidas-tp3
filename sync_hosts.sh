#!/bin/bash

# sync_hosts.sh
# Synchronize contents of ~/lucia_gonza across all MPI hosts

HOSTFILE="ips.txt"
USER="gonza"
BASEDIR="/home/$USER/lucia_gonza"
IDENTITY_FILE="$HOME/.ssh/desktop"  # <-- change this path to your key

LOCAL_IP=$(hostname -I | awk '{print $1}')
LOCAL_HOSTNAME=$(hostname)

echo "Synchronizing $BASEDIR to all hosts listed in $HOSTFILE..."
echo "Using identity file: $IDENTITY_FILE"
echo "Local IP: $LOCAL_IP"
echo "Local hostname: $LOCAL_HOSTNAME"
echo

while read -r HOST; do
    [[ -z "$HOST" || "$HOST" == \#* ]] && continue

    if [[ "$HOST" == "$LOCAL_IP" || "$HOST" == "$LOCAL_HOSTNAME" || "$HOST" == "localhost" ]]; then
        echo "Skipping local host ($HOST)"
        continue
    fi

    echo "Syncing to $HOST..."

    # Recommended: incremental sync (keeps old files)
    rsync -av -e "ssh -i $IDENTITY_FILE" "$BASEDIR/" "$USER@$HOST:$BASEDIR/"

    # If you want full overwrite (mirror), uncomment these instead:
    # ssh -i "$IDENTITY_FILE" "$USER@$HOST" "rm -rf $BASEDIR && mkdir -p $BASEDIR"
    # rsync -av --delete -e "ssh -i $IDENTITY_FILE" "$BASEDIR/" "$USER@$HOST:$BASEDIR/"

    echo "Done with $HOST"
    echo
done < "$HOSTFILE"

echo "All hosts synchronized."
