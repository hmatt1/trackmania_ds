import os

# Mapping of old include to new include
include_mapping = {
    'overlay2/race_hud.h': 'overlay2/ov002_race_hud.h',
    'overlay2/player.h': 'overlay2/ov002_player.h',
    'overlay2/editor_test_drive.h': 'overlay2/ov002_editor_test_drive.h',
}

# Find all .cpp and .h files in src (excluding vendor)
for root, dirs, files in os.walk('src'):
    if 'vendor' in root:
        continue
    for f in files:
        if f.endswith('.cpp') or f.endswith('.h'):
            path = os.path.join(root, f)
            with open(path, 'r', encoding='utf-8', errors='ignore') as fp:
                content = fp.read()
            original = content
            for old, new in include_mapping.items():
                content = content.replace(f'"{old}"', f'"{new}"')
            if content != original:
                with open(path, 'w', encoding='utf-8', newline='') as fp:
                    fp.write(content)
                print(f'Updated includes in {path}')

print('Done')
