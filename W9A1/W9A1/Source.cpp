/* probID: W9-A1-Rotation */



node* rotate_dir(node* r, bool dir) {
    if (dir) {  // Right rotation
        node* new_root = r->lc;

        // Update the left child of r
        r->lc = new_root->rc;
        if (new_root->rc) new_root->rc->p = r;

        // Update parent pointers
        new_root->rc = r;
        new_root->p = r->p;
        if (r->p) {
            if (r->p->lc == r)
                r->p->lc = new_root;
            else
                r->p->rc = new_root;
        }
        r->p = new_root;

        // Update sizes
        new_root->r_sz = r->r_sz + (r->lc ? r->lc->l_sz + r->lc->r_sz + 1 : 0) + 1;
        r->l_sz = (r->lc ? r->lc->l_sz + r->lc->r_sz + 1 : 0);

        return new_root;

    }
    else {  // Left rotation
        node* new_root = r->rc;

        // Update the right child of r
        r->rc = new_root->lc;
        if (new_root->lc) new_root->lc->p = r;

        // Update parent pointers
        new_root->lc = r;
        new_root->p = r->p;
        if (r->p) {
            if (r->p->lc == r)
                r->p->lc = new_root;
            else
                r->p->rc = new_root;
        }
        r->p = new_root;

        // Update sizes
        new_root->l_sz = r->l_sz + (r->rc ? r->rc->l_sz + r->rc->r_sz + 1 : 0) + 1;
        r->r_sz = (r->rc ? r->rc->l_sz + r->rc->r_sz + 1 : 0);

        return new_root;
    }
}

