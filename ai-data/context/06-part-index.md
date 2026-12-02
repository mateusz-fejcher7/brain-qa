# Part index

Each row: part id = file name (without .md) in the ai-data folder.
"Aliases" are other names and abbreviations for the same part.

> **Note:** reference only. The app does not read this file. It lists the part files directly
> and takes each display name from the file's first `# Title` line.

| Part id | Display name | Aliases | Region group |
|---|---|---|---|
| cerebral-cortex | Cerebral cortex | cortex, neocortex, grey matter surface | Cerebrum |
| frontal-lobe | Frontal lobe | frontal, lobus frontalis | Cerebrum |
| prefrontal-cortex | Prefrontal cortex | PFC, prefrontal | Cerebrum |
| motor-cortex | Motor cortex | primary motor cortex, M1, precentral gyrus | Cerebrum |
| parietal-lobe | Parietal lobe | parietal, lobus parietalis | Cerebrum |
| somatosensory-cortex | Somatosensory cortex | S1, postcentral gyrus, sensory cortex | Cerebrum |
| temporal-lobe | Temporal lobe | temporal, lobus temporalis | Cerebrum |
| occipital-lobe | Occipital lobe | occipital, visual cortex, V1 | Cerebrum |
| insular-cortex | Insular cortex | insula, island of Reil | Cerebrum |
| cingulate-cortex | Cingulate cortex | cingulate gyrus, ACC | Cerebrum / limbic |
| brocas-area | Broca's area | broca, inferior frontal gyrus | Cerebrum / language |
| wernickes-area | Wernicke's area | wernicke, posterior superior temporal | Cerebrum / language |
| olfactory-bulb | Olfactory bulb | olfactory, smell bulb | Cerebrum / base |
| limbic-system | Limbic system | limbic | Deep / network |
| hippocampus | Hippocampus | hippocampal formation, sea horse | Deep / limbic |
| amygdala | Amygdala | amygdaloid body | Deep / limbic |
| basal-ganglia | Basal ganglia | striatum, caudate, putamen, globus pallidus | Deep |
| thalamus | Thalamus | thalami | Diencephalon |
| hypothalamus | Hypothalamus | hypothalami | Diencephalon |
| pituitary-gland | Pituitary gland | hypophysis, pituitary | Diencephalon / base |
| pineal-gland | Pineal gland | epiphysis, pineal body | Diencephalon |
| corpus-callosum | Corpus callosum | callosum, callosal | White matter |
| ventricles | Ventricles | lateral ventricle, third ventricle, fourth ventricle, CSF cavities | Fluid system |
| cerebellum | Cerebellum | little brain, cerebellar | Hindbrain |
| brainstem | Brainstem | brain stem, trunk | Brainstem |
| midbrain | Midbrain | mesencephalon, tectum, tegmentum | Brainstem |
| pons | Pons | pontine, bridge | Brainstem |
| medulla-oblongata | Medulla oblongata | medulla, myelencephalon | Brainstem |

## Hierarchy (parent contains child)
- Cerebral cortex: frontal lobe (prefrontal cortex, motor cortex, Broca's area), parietal lobe (somatosensory cortex), temporal lobe (Wernicke's area, auditory cortex), occipital lobe (visual cortex), insular cortex, cingulate cortex.
- Limbic system: hippocampus, amygdala, cingulate cortex, hypothalamus, parts of thalamus.
- Brainstem: midbrain, pons, medulla oblongata.
- Diencephalon: thalamus, hypothalamus, pineal gland, pituitary connection.

## Adding a part
Add a `<part-id>.md` file to the ai-data folder, using the same headings as the other part files. The app picks it up on the next start.
