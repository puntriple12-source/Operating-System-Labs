Read-Host "Now copy your README text, then click here and press Enter"
$repo = "C:\Users\LOQ\Desktop\labs-push"
$file = "$repo\Desktop\Operating-System-Labs\LAB-8\README.md"
$text = Get-Clipboard -Raw
if ($text -and $text.Contains("## ")) {
  Set-Content -Path $file -Value $text -Encoding utf8
  git -C $repo add Desktop/Operating-System-Labs/LAB-8/README.md
  git -C $repo commit -m "Add LAB-8 README"
  git -C $repo push
} else { "Clipboard does not contain your README. Run the block again." }
