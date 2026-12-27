# Campagnes de fuzzing (GitHub Actions, gratuit sur depot public)

Deux decodeurs open source embarques dans WhatsApp iOS 26.49, fuzzes avec AFL++ dans la configuration de l'application :
- `dav1d/` : dav1d 1.5.1 (AV1 des appels), harnais avec grain desactive, limite 1 843 200 px, 1-2 fils, allocateur par defaut.
- `openh264/` : OpenH264 base 28305565 + reports de correctifs + affichage calque sur le binaire WhatsApp, mutateur grammatical H.264.

Chaque workflow tourne ~5h30 toutes les 6 h (3 instances : CMPLOG+LAF+SAND, NGRAM, MOpt), reprend le corpus du run precedent (cache)
et publie les plantages rejoues sous ASan en artefacts. Rien n'est exploite : un plantage = defaut a analyser (niveau 3 dans le harnais).
