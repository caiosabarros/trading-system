git add .
read -rp "Commit message:" message
if [ -z "$message" ]; then
	message="update"
fi

git commit -m "$message"

git push
